#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    int err = 0;
    int flag = 0;
    int exp = bits_get_exponent(value_1) - bits_get_exponent(value_2);
    s21_decimal N;
    s21_decimal D;
    s21_decimal R = {0};
    int sign = bits_get_sign(value_1) ^ bits_get_sign(value_2);
    bits_reset(result);
    bits_copy(value_1, &N);
    bits_copy(value_2, &D);
    if ((D.bits[0] | D.bits[1] | D.bits[2]) == 0) {
        err = 3;
        flag = 1;
    } else if (N.bits[0] == 0 && N.bits[1] == 0 && N.bits[2] == 0) {
        flag = 1;
    }
    if ((bits_get_exponent(D) > 0) && !err) {
        bits_set_exponent(&D, 0);
    }
    if (bits_get_exponent(N) > 0){
        bits_set_exponent(&N, 0);
    }
    bits_set_sign(&N, 0);
    bits_set_sign(&D, 0);
    while (!err && exp != 29 && (N.bits[0] | N.bits[1] | N.bits[2]) != 0 && !flag){
        int k = 0;
        int f = 0;
        while (s21_is_less(D, N) || s21_is_equal(D, N)) {
            k++;
            s21_decimal T;
            s21_sub(N, D, &T);
            bits_copy(T, &N);
            f = 1;
        } 
        if (!f) {
            exp++;
            bits_multiply_ten(&N);
        } else {

            uint64_t temp = (uint64_t)R.bits[0] * 10 + k;
            R.bits[0] = (uint32_t)temp;
            uint64_t carry = temp >> 32;

            temp = (uint64_t)R.bits[1] * 10 + carry;
            R.bits[1] = (uint32_t)temp;
            carry = temp >> 32;

            temp = (uint64_t)R.bits[2] * 10 + carry;
            R.bits[2] = (uint32_t)temp;
            carry = temp >> 32;

            if (carry != 0) {
                flag = 1;
            }
        }
    }
    if (exp == 29 && !err) {
        exp--;
        int k = 0;
        while(s21_is_less(D, N) || s21_is_equal(D, N)) {
            k++;
            s21_decimal T;
            s21_sub(N, D, &T);
            bits_copy(T, &N);
        } 
        if(k){

            uint64_t temp = (uint64_t)R.bits[0] * 10 + k;
            R.bits[0] = (uint32_t)temp;
            uint64_t carry = temp >> 32;

            temp = (uint64_t)R.bits[1] * 10 + carry;
            R.bits[1] = (uint32_t)temp;
            carry = temp >> 32;

            temp = (uint64_t)R.bits[2] * 10 + carry;
            R.bits[2] = (uint32_t)temp;
            carry = temp >> 32;

            if (carry != 0) {
                err = 1;
            }
        }
        if (!err){
            s21_decimal T;
            bits_copy(R, &T);
            bits_set_exponent(&T, 1);
            s21_round(T, &R);
        }
    } else if (exp < 0 && !err) {
        while (exp < 0){
            bits_multiply_ten(&R);
            exp++;
        }
    }
    if (!err && R.bits[0] == 0 && R.bits[1] == 0 && R.bits[2] == 0 && (N.bits[0] | N.bits[1] | N.bits[2]) != 0) {
        err = 2;
    } 
    if (!err) {
        bits_copy(R, result);
        bits_set_exponent(result, exp);
        bits_set_sign(result, sign);
    }
    return err;
}
