#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
    int err = 0;
    bits_copy(value, result);
    if (bits_get_sign(value)){
        bits_set_sign(result, 0);
    }
    else {
        bits_set_sign(result, 1);
    }
    return err;
}