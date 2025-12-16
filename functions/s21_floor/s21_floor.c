#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
    int err = 0;
    int exp = bits_get_exponent(value);
    bits_copy(value, result);
    int round = 0;
    for (int i = 0; i < exp; i++) {
        round = bits_divide_ten(result);
    }
    if (exp > 0) {
        exp--;
        bits_set_exponent(result, exp);
    }
    if (bits_get_sign(value) && round){
        int flag = 0;
        for (int i = 0; i < 2; i++) {
            if((unsigned int)result->bits[i] != MAX_INT && !flag){
                result->bits[i] = (unsigned int)result->bits[i] + 1;
                flag = 1;
            }
        }
        if (!flag) {
            err = 1;
        }
    }
    return err;
}