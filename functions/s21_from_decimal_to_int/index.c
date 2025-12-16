#include <limits.h>
#include <stdbool.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) return 1;
  int error = 0;

  s21_decimal truncated = src;
  int exponent = bits_get_exponent(src);
  int sign = bits_get_sign(src);

  for (int i = 0; i < exponent; i++) bits_divide_ten(&truncated);

  uint32_t val = (uint32_t)truncated.bits[0];
  bool is_int_overflow = truncated.bits[1] != 0 || truncated.bits[2] != 0;

  if (is_int_overflow) error = 1;
  if (!is_int_overflow && !sign) {
    if (val > (uint32_t)INT_MAX)
      error = 1;
    else
      *dst = (int)val;
  }
  if (!is_int_overflow && sign) {
    if (val > 2147483648U) error = 1;
    if (val == 2147483648U)
      *dst = INT_MIN;
    else
      *dst = -(int)val;
  }

  return error;
}