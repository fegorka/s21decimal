#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_truncate(s21_decimal value, s21_decimal *result){
    int err = 0;
    int exp = bits_get_exponent(value);
    bits_copy(value, result);
    for (int i = 0; i < exp; i++) {
        bits_divide_ten(result);
    }
    if (exp > 0) {
        exp--;
        bits_set_exponent(result, exp);
    }
    return err;
}