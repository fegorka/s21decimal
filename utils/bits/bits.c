#include "bits.h"

int bits_get_sign(const s21_decimal num) {
  return ((uint32_t)num.bits[3] >> 31) & 1;
}

int bits_get_exponent(const s21_decimal num) {
  return ((uint32_t)num.bits[3] >> 16) & BITS_MASK_8;
}

void bits_get_mantissa(const s21_decimal num, uint32_t mantissa[3]) {
  assert(mantissa);
  for (int i = 0; i < 3; i++) mantissa[i] = (uint32_t)num.bits[i];
}

void bits_set_mantissa(s21_decimal *num, const uint32_t mantissa[3]) {
  assert(num && mantissa);
  for (int i = 0; i < 3; i++) num->bits[i] = mantissa[i];
}

void bits_set_sign(s21_decimal *num, int sign) {
  assert(num && sign >= 0 && sign <= 1);
  num->bits[3] = (int)(((uint32_t)num->bits[3] & ~BITS_MASK_SIGN) |
                       ((uint32_t)(sign & BITS_MASK_1) << 31));
}

void bits_set_exponent(s21_decimal *num, int exponent) {
  assert(num && exponent >= 0 && exponent <= 28);
  num->bits[3] = (int)(((uint32_t)num->bits[3] & BITS_MASK_EXPONENT) |
                       ((uint32_t)(exponent & BITS_MASK_8) << 16));
}

bool bits_multiply_ten(s21_decimal *num) {
  uint64_t remainder = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t temp = (uint64_t)(unsigned int)num->bits[i] * 10 + remainder;
    num->bits[i] = (int)(temp & BITS_MASK_UNIT);
    remainder = temp >> 32;
  }
  return remainder > 0;
}

int bits_divide_ten(s21_decimal *num) {
  uint64_t remainder = 0;
  for (int i = 2; i >= 0; i--) {
    uint64_t current = (unsigned int)num->bits[i];
    uint64_t full = current + (remainder << 32);
    uint64_t quotient = full / 10;
    remainder = full % 10;
    num->bits[i] = (int)quotient;
  }
  return (int)remainder;
}

bool bits_add_mantisses(const s21_decimal first, const s21_decimal second,
                        uint32_t res[3]) {
  uint64_t remainder = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t temp;
    uint64_t first_u = (uint64_t)(unsigned int)first.bits[i];
    uint64_t second_u = (uint64_t)(unsigned int)second.bits[i];
    temp = first_u + second_u + remainder;
    res[i] = (uint32_t)(temp & BITS_MASK_UNIT);
    remainder = temp >> 32;
  }
  return remainder > 0;
}

bool bits_sub_mantisses(const s21_decimal first, const s21_decimal second,
                        uint32_t res[3]) {
  uint64_t remainder = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t first_u = (uint64_t)(unsigned int)first.bits[i];
    uint64_t second_u = (uint64_t)(unsigned int)second.bits[i];
    uint64_t current_second = second_u + remainder;

    if (first_u < current_second) {
      res[i] = (uint32_t)((first_u + BITS_BASE_UNIT_32) - current_second);
      remainder = 1;
    } else {
      res[i] = (uint32_t)(first_u - current_second);
      remainder = 0;
    }
  }
  return remainder > 0;
}

void bits_to_positive(s21_decimal *num) { bits_set_sign(num, 0); }

void bits_to_negative(s21_decimal *num) { bits_set_sign(num, 1); }

void bits_copy(const s21_decimal src, s21_decimal *dest) { *dest = src; }

void bits_reset(s21_decimal *num) {
  for (int i = 0; i < 4; i++) num->bits[i] = 0;
}

bool bits_max_of_mantissas(const s21_decimal first, const s21_decimal second,
                           s21_decimal *res) {
  uint32_t m1[3], m2[3];
  bits_get_mantissa(first, m1);
  bits_get_mantissa(second, m2);
  bool first_is_larger = false;
  bool is_found_diff = false;

  for (int i = 2; !is_found_diff && i >= 0; i--) {
    if (m1[i] > m2[i]) {
      first_is_larger = true;
      is_found_diff = true;
    } else if (m1[i] < m2[i]) {
      first_is_larger = false;
      is_found_diff = true;
    }
  }

  if (is_found_diff && first_is_larger) *res = first;
  if (is_found_diff && !first_is_larger) *res = second;
  if (!is_found_diff) *res = first;

  return !is_found_diff;
}

bool bits_normalize_up(s21_decimal *num) {
  bool is_overflow = bits_multiply_ten(num);
  int exponent = bits_get_exponent(*num);
  if (!is_overflow && exponent < 28) bits_set_exponent(num, exponent + 1);
  return is_overflow;
}

bool bits_normalize_down(s21_decimal *num) {
  int exponent = bits_get_exponent(*num);
  bool is_underflow = exponent <= 0;
  if (!is_underflow) bits_divide_ten(num);
  if (!is_underflow) bits_set_exponent(num, exponent - 1);
  return is_underflow;
}

bool bits_bank_rounding(s21_decimal *num, int remainder) {
  bool is_overflow = false;
  if (remainder > 5 || (remainder == 5 && (num->bits[0] & 1))) {
    s21_decimal one = {{1, 0, 0, 0}};
    uint32_t res[3] = {0};
    is_overflow = bits_add_mantisses(*num, one, res);
    bits_set_mantissa(num, res);
  }
  return is_overflow;
}

void bits_compare_by_exponent(s21_decimal *first, s21_decimal *second) {
  bool is_first_overflow = false;
  bool is_second_overflow = false;
  while (!is_first_overflow &&
         bits_get_exponent(*first) < bits_get_exponent(*second)) {
    s21_decimal tmp = *first;
    if (bits_multiply_ten(&tmp)) is_first_overflow = true;
    if (!is_first_overflow) {
      *first = tmp;
      bits_set_exponent(first, bits_get_exponent(*first) + 1);
    }
  }
  while (!is_second_overflow &&
         bits_get_exponent(*second) < bits_get_exponent(*first)) {
    s21_decimal tmp = *second;
    if (bits_multiply_ten(&tmp)) is_second_overflow = true;
    if (!is_second_overflow) {
      *second = tmp;
      bits_set_exponent(second, bits_get_exponent(*second) + 1);
    }
  }
  while (bits_get_exponent(*first) > bits_get_exponent(*second)) {
    int remainder = bits_divide_ten(first);
    bits_set_exponent(first, bits_get_exponent(*first) - 1);
    bits_bank_rounding(first, remainder);
  }
  while (bits_get_exponent(*second) > bits_get_exponent(*first)) {
    int remainder = bits_divide_ten(second);
    bits_set_exponent(second, bits_get_exponent(*second) - 1);
    bits_bank_rounding(second, remainder);
  }
}

bool bits_is_same_exponent(const s21_decimal first, const s21_decimal second) {
  return bits_get_exponent(first) == bits_get_exponent(second);
}

bool bits_is_same_mantissa(const s21_decimal first, const s21_decimal second) {
  uint32_t m1[3], m2[3];
  bits_get_mantissa(first, m1);
  bits_get_mantissa(second, m2);
  return (m1[0] == m2[0] && m1[1] == m2[1] && m1[2] == m2[2]);
}

bool bits_is_positive(const s21_decimal num) { return bits_get_sign(num) == 0; }

bool bits_is_negative(const s21_decimal num) { return !bits_is_positive(num); }

bool bits_is_same_sign(const s21_decimal first_num,
                       const s21_decimal second_num) {
  return bits_get_sign(first_num) == bits_get_sign(second_num);
}