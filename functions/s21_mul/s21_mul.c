#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

static void multiply_bits(const s21_decimal *value_1,
                          const s21_decimal *value_2, uint64_t res[6]);
static void normalize_exponent(uint64_t res[6], int *exp, int *err);
static void set_result(s21_decimal *result, const uint64_t res[6], int exp,
                       int sign, int err);

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int err = 0;
  int exp = bits_get_exponent(value_1) + bits_get_exponent(value_2);
  int sign = bits_get_sign(value_1) ^ bits_get_sign(value_2);
  uint64_t res[6] = {0, 0, 0, 0, 0, 0};
  multiply_bits(&value_1, &value_2, res);
  if (exp > 28) {
    normalize_exponent(res, &exp, &err);
  }
  if (res[3] > 0 || res[4] > 0 || res[5] > 0) {
    err = 1;
  }
  set_result(result, res, exp, sign, err);

  return err;
}

static void multiply_bits(const s21_decimal *value_1,
                          const s21_decimal *value_2, uint64_t res[6]) {
  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      uint64_t val1 = (uint64_t)(uint32_t)value_1->bits[i];
      uint64_t val2 = (uint64_t)(uint32_t)value_2->bits[j];
      uint64_t temp = res[i + j] + val1 * val2 + carry;
      res[i + j] = temp & 0xFFFFFFFF;
      carry = temp >> 32;
    }
    res[i + 3] += carry;
  }
}

static void normalize_exponent(uint64_t res[6], int *exp, int *err) {
  uint64_t remainder = 0;
  while (*exp > 28) {
    (*exp)--;
    remainder = 0;
    for (int i = 5; i >= 0; i--) {
      uint64_t value = (remainder << 32) | res[i];
      res[i] = value / 10;
      remainder = value % 10;
    }
  }
  if (res[0] == 0 && res[1] == 0 && res[2] == 0 && res[3] == 0 && res[4] == 0 &&
      res[5] == 0) {
    *err = 2;
  }
  if (remainder >= 5) {
    int flag = 0;
    for (int i = 0; i <= 5; i++) {
      if (res[i] != MAX_INT && !flag) {
        res[i]++;
        flag = 1;
      }
    }
  }
}

static void set_result(s21_decimal *result, const uint64_t res[6], int exp,
                       int sign, int err) {
  if (!err) {
    bits_reset(result);
    result->bits[0] = (int)(res[0] & 0xFFFFFFFF);
    result->bits[1] = (int)(res[1] & 0xFFFFFFFF);
    result->bits[2] = (int)(res[2] & 0xFFFFFFFF);
    bits_set_exponent(result, exp);
    bits_set_sign(result, sign);
  }
}