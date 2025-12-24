#include <math.h>
#include <stdio.h>

#include "../../s21_decimal.h"
#include "../../utils/decimal/decimal.h"

// float [0-22] mant, [23-30] expo, [32] sign
int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (!dst) return 1;

  uint32_t mantissa[3] = {0};
  bits_get_mantissa(src, mantissa);
  int expo = bits_get_exponent(src);
  int sign = bits_get_sign(src);

  *dst = (float)(mantissa[0] / (pow(10, expo)));
  if (sign) {
    *dst *= -1;
  }
  printf("%.20f ", *dst);

  int error = 0;
  return error;
}