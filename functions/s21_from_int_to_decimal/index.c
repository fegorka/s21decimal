#include <limits.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  if (!dst) return 1;

  int error = 0;
  *dst = (s21_decimal){0};

  if (src < 0) {
    bits_set_sign(dst, 1);
    dst->bits[0] = -src;
  } else {
    bits_set_sign(dst, 0);
    dst->bits[0] = src;
  }

  return error;
}