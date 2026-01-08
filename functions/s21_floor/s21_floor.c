#include <stdio.h> // TO DEL

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int err = 0;
  int exp = bits_get_exponent(value);
  s21_decimal R;
  bits_copy(value, &R);
  int round = 0;

  printf("\n--- DEBUG s21_floor START ---\n");
  printf("Input bits[0]: %u, Exp: %d, Sign: %d\n", value.bits[0], exp, bits_get_sign(value));

  for (int i = 0; i < exp; i++) {
    int current_rem = bits_divide_ten(&R);

    printf("Step %d: Remainder from divide_ten = %d. Old round val = %d. ", i, current_rem, round);

    round = current_rem;

    printf("New round val = %d\n", round);
  }

  if (exp > 0) {
    bits_set_exponent(result, 0);
    }

    printf("CHECK: Sign is %d, Final Round is %d. Need correction? %s\n",
           bits_get_sign(value), round, (bits_get_sign(value) && round) ? "YES" : "NO");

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
    printf("--- DEBUG s21_floor END ---\n");
    return err;
  }