#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../s21_decimal.h"
#include "../../utils/decimal/decimal.h"

long long s21_round_to_7_sig_digits(double value, int* final_scale) {
  long long result = 0;
  double abs_val = fabs(value);
  int log10_val = (int)floor(log10(abs_val));
  int scale;
  double scaled;

  if (log10_val > 6) {
    scale = log10_val - 6;
    scaled = abs_val * pow(10.0, -scale);
  } else {
    scale = 6 - log10_val;
    scaled = abs_val * pow(10.0, scale);
  }

  long long int_part = (long long)floor(scaled);
  double frac_part = scaled - int_part;
  long long rounded;

  if (frac_part < 0.5) {
    rounded = int_part;
  } else if (frac_part > 0.5) {
    rounded = int_part + 1;
  } else {
    if (int_part % 2 == 0) {
      rounded = int_part;
    } else {
      rounded = int_part + 1;
    }
  }
  result = rounded;
  if (log10_val > 6) {
    *final_scale = 0;
  } else {
    *final_scale = scale;
  }

  return result;
}

int s21_from_float_to_decimal(float src, s21_decimal* dst) {  // 82.256
  if (!dst) return 1;
  int error = 0;

  if (isinf(src) || isnan(src)) error = 1;

  double abs_val = fabs(src);
  if (abs_val != 0.0 && abs_val < 1E-28) {
    *dst = (s21_decimal){0};
    error = 1;
  }
  if (abs_val > 79228162514264337593543950335.0) error = 1;

  if (!error) {
    if (abs_val == 0) {
      *dst = (s21_decimal){0};
    } else {
      int sign = 0;
      int scale = 0;
      uint32_t mantissa[3] = {0};
      *dst = (s21_decimal){0};

      union {
        float f;
        uint32_t u;
      } conv = {src};

      uint32_t bits = conv.u;
      sign = (bits >> 31) & 1;

      long long big_mant = s21_round_to_7_sig_digits(abs_val, &scale);

      while (big_mant % 10 == 0 && scale > 0) {
        big_mant /= 10;
        scale--;
      }

      mantissa[0] = (uint32_t)big_mant;
      mantissa[1] = (uint32_t)(big_mant >> 32);
      mantissa[2] = 0;

      bits_set_exponent(dst, scale);
      bits_set_mantissa(dst, mantissa);
      bits_set_sign(dst, sign);
    }
    // printf(" big_mant: %lld, scale: %d, mantissa: {%u, %u, %u}\n", big_mant,
    // scale, mantissa[0], mantissa[1], mantissa[2]);
  }

  return error;
}