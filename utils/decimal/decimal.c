#include "decimal.h"

static void handle_overflow_round(s21_decimal *f, s21_decimal *s, uint32_t *m,
                                  int *exp) {
  int rem1 = bits_divide_ten(f);
  int rem2 = bits_divide_ten(s);
  int total_rem = rem1 + rem2;
  bits_add_mantisses(*f, *s, m);

  if (total_rem >= 10) {
    s21_decimal tmp = {{0}}, one = {{1, 0, 0, 0}};
    bits_set_mantissa(&tmp, m);
    bits_add_mantisses(tmp, one, m);
    total_rem -= 10;
  }
  if (total_rem > 5 || (total_rem == 5 && (m[0] & 1))) {
    s21_decimal tmp = {{0}}, one = {{1, 0, 0, 0}};
    bits_set_mantissa(&tmp, m);
    bits_add_mantisses(tmp, one, m);
  }
  (*exp)--;
}

int decimal_add_sub(s21_decimal first, s21_decimal second, s21_decimal *res,
                    decimal_add_sub_t type) {
  int code = 0, sign_res;
  s21_decimal first_cpy, second_cpy, max;
  uint32_t m_new[3] = {0};
  bool is_overflow = false;

  bits_reset(res);
  bits_copy(first, &first_cpy);
  bits_copy(second, &second_cpy);
  bits_compare_by_exponent(&first_cpy, &second_cpy);

  int sign = bits_get_sign(first_cpy);
  int exp = bits_get_exponent(first_cpy);
  bool is_same_sign = bits_is_same_sign(first_cpy, second_cpy);
  bool is_do_add =
      (is_same_sign && type == ADD) || (!is_same_sign && type == SUB);

  bits_max_of_mantissas(first_cpy, second_cpy, &max);
  bool first_max = bits_is_same_mantissa(max, first_cpy);

  if (is_do_add) is_overflow = bits_add_mantisses(first_cpy, second_cpy, m_new);
  if (is_do_add && is_overflow && exp > 0) {
    handle_overflow_round(&first_cpy, &second_cpy, m_new, &exp);
    is_overflow = false;
  }
  if (!is_do_add)
    bits_sub_mantisses(first_max ? first_cpy : second_cpy,
                       first_max ? second_cpy : first_cpy, m_new);
  if (is_overflow) return (sign) ? 2 : 1;
  if (m_new[0] || m_new[1] || m_new[2]) {
    bits_set_mantissa(res, m_new);
    bits_set_exponent(res, exp);
    sign_res = (!is_do_add && !first_max) ? !sign : sign;
    bits_set_sign(res, sign_res);
  }
  return code;
}

s21_decimal create_decimal(const uint32_t *mantissa, int exponent, int sign) {
  s21_decimal d = {0};
  bits_set_mantissa(&d, mantissa);
  bits_set_exponent(&d, exponent);
  bits_set_sign(&d, sign);
  return d;
}