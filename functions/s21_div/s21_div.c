#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

static int div_handle_zero_cases(s21_decimal D, s21_decimal N, int *flag);
static void div_normalize_values(s21_decimal *N, s21_decimal *D, int *err);
static int div_subtract_while_greater(s21_decimal *N, s21_decimal D);
static int div_update_remainder(s21_decimal *R, int k);
static void div_main_loop(s21_decimal *N, s21_decimal D, s21_decimal *R, 
                         int *exp, int *flag, int *err);
static void div_handle_exp_29(s21_decimal *N, s21_decimal D, s21_decimal *R, 
                             int *exp, int *err);
static void div_adjust_negative_exp(s21_decimal *R, int *exp);
static int div_check_small_result(s21_decimal R, s21_decimal N);

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    int err = 0;
    int flag = 0;
    bits_reset(result);
    err = div_handle_zero_cases(value_2, value_1, &flag);
    if (!err) {
        int exp = bits_get_exponent(value_1) - bits_get_exponent(value_2);
        int sign = bits_get_sign(value_1) ^ bits_get_sign(value_2);
        s21_decimal N, D, R = {0};
        bits_copy(value_1, &N);
        bits_copy(value_2, &D);
        div_normalize_values(&N, &D, &err);
        if (!err && !flag) {
            div_main_loop(&N, D, &R, &exp, &flag, &err);
        }
        if (!err && exp == 29) {
            div_handle_exp_29(&N, D, &R, &exp, &err);
        }
        if (!err && exp < 0) {
            div_adjust_negative_exp(&R, &exp);
        }
        if (!err) {
            err = div_check_small_result(R, N);
        }
        if (!err) {
            bits_copy(R, result);
            bits_set_exponent(result, exp);
            bits_set_sign(result, sign);
        }
    }
    return err;
}

static int div_handle_zero_cases(s21_decimal D, s21_decimal N, int *flag) {
    int err = 0;
    if ((D.bits[0] | D.bits[1] | D.bits[2]) == 0) {
        err = 3;
        *flag = 1;
    } else if (N.bits[0] == 0 && N.bits[1] == 0 && N.bits[2] == 0) {
        *flag = 1;
    }
    return err;
}

static void div_normalize_values(s21_decimal *N, s21_decimal *D, int *err) {
    if (!(*err) && bits_get_exponent(*D) > 0) {
        bits_set_exponent(D, 0);
    }
    if (bits_get_exponent(*N) > 0) {
        bits_set_exponent(N, 0);
    }
    bits_set_sign(N, 0);
    bits_set_sign(D, 0);
}

static int div_subtract_while_greater(s21_decimal *N, s21_decimal D) {
    int k = 0;
    while (s21_is_less(D, *N) || s21_is_equal(D, *N)) {
        k++;
        s21_decimal T;
        s21_sub(*N, D, &T);
        bits_copy(T, N);
    }
    return k;
}

static int div_update_remainder(s21_decimal *R, int k) {
    int overflow = 0;
    uint64_t temp = (uint64_t)R->bits[0] * 10 + k;
    uint64_t carry = temp >> 32;
    R->bits[0] = (uint32_t)temp;
    temp = (uint64_t)R->bits[1] * 10 + carry;
    carry = temp >> 32;
    R->bits[1] = (uint32_t)temp;
    temp = (uint64_t)R->bits[2] * 10 + carry;
    carry = temp >> 32;
    R->bits[2] = (uint32_t)temp;
    if (carry != 0) {
        overflow = 1;
    }
    return overflow;
}

static void div_main_loop(s21_decimal *N, s21_decimal D, s21_decimal *R, 
                         int *exp, int *flag, int *err) {
    while (!(*err) && *exp != 29 && 
           (N->bits[0] | N->bits[1] | N->bits[2]) != 0 && !(*flag)) {
        int f = 0;
        if (s21_is_less(D, *N) || s21_is_equal(D, *N)) {
            int k = div_subtract_while_greater(N, D);
            f = 1;
            if (div_update_remainder(R, k)) {
                *flag = 1;
            }
        }
        if (!f) {
            (*exp)++;
            bits_multiply_ten(N);
        }
    }
}

static void div_handle_exp_29(s21_decimal *N, s21_decimal D, s21_decimal *R, 
                             int *exp, int *err) {
    (*exp)--;
    int k = div_subtract_while_greater(N, D);
    if (k) {
        if (div_update_remainder(R, k)) {
            *err = 1;
        }
    }
    if (!(*err)) {
        s21_decimal T;
        bits_copy(*R, &T);
        bits_set_exponent(&T, 1);
        s21_round(T, R);
    }
}

static void div_adjust_negative_exp(s21_decimal *R, int *exp) {
    while (*exp < 0) {
        bits_multiply_ten(R);
        (*exp)++;
    }
}

static int div_check_small_result(s21_decimal R, s21_decimal N) {
    int err = 0;
    if (R.bits[0] == 0 && R.bits[1] == 0 && R.bits[2] == 0 && 
        (N.bits[0] | N.bits[1] | N.bits[2]) != 0) {
        err = 2;
    }
    return err;
}