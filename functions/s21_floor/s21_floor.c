#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int err = 0;
  int exp = bits_get_exponent(value);
  s21_decimal R;
  bits_copy(value, &R);
  int round = 0;
  for (int i = 0; i < exp; i++) {
    int current_rem = bits_divide_ten(&R);
    if (current_rem){
      round = current_rem;
    }
  }
  if (exp > 0) {
    bits_set_exponent(result, 0);
  }
  if (bits_get_sign(value) && round) {
      int flag = 0;
      for (int i = 0; i < 2; i++) {
        if ((unsigned int)R.bits[i] != MAX_INT && !flag) {
          R.bits[i] = (unsigned int)R.bits[i] + 1;
          flag = 1;
        }
      }
      if (!flag) {
        err = 1;
      }
    }
    if (!err) {
      bits_copy(R, result);
      bits_set_exponent(result, 0);
    }
    return err;
  }