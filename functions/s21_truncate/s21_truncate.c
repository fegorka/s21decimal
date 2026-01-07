#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int err = 0;
  int exp = bits_get_exponent(value);
  s21_decimal R;
  bits_copy(value, &R);
  for (int i = 0; i < exp; i++) {
    bits_divide_ten(&R);
  }
  bits_copy(R, result);
  bits_set_exponent(result, 0);
  return err;
}