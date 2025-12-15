#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"
#include <limits.h>
//#include "../../utils/decimal/decimal.h"

int s21_get_bit(s21_decimal decl, int index) {
  int num_int = index / 32;
  int num_bit = index % 32;
  return (decl.bits[num_int] & (1u << num_bit)) >> num_bit;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
    int error = 0;
    int data = 0;
    int exponent = bits_get_exponent(src);

    //сборка и отбрасывание дробной части
    for (int i = exponent +30; i>= exponent; --i) {
        data <<= 1;
        data |= s21_get_bit(src, i);
    }

    if (bits_get_sign(src)) {
        data = -data;
    }

    //защитка от переполнения
    if (data > INT_MAX || data < INT_MIN) {
        error = 1;
    } else {
        *dst = data; 
    }
    return error;
}

