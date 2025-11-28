#include "decimal.h"

int decimal_add_sub(s21_decimal first, s21_decimal second, s21_decimal *res, decimal_add_sub_t type) {
    int code = 0;
    s21_decimal first_cpy, second_cpy, max;
    uint32_t mantissa_new[3] = {0};
    bool is_overflow = false;

    bits_copy(first, &first_cpy);
    bits_copy(second, &second_cpy);
    bits_compare_by_exponent(&first_cpy, &second_cpy);

    int sign = bits_get_sign(first_cpy);
    bool is_same_sign = bits_is_same_sign(first_cpy, second_cpy);
    bool is_should_add = (is_same_sign && type == ADD) || (!is_same_sign && type == SUB);
    bool is_equal_mantissas = bits_max_of_mantissas(first_cpy, second_cpy, &max);
    bool is_zero_res = (!is_should_add && is_equal_mantissas);
    bool is_first_max = bits_is_same_mantissa(max, first_cpy);

    if (is_should_add) is_overflow = bits_add_mantisses(first_cpy, second_cpy, mantissa_new);
    if (!is_should_add && is_first_max)
        is_overflow = bits_sub_mantisses(first_cpy, second_cpy, mantissa_new);
    if(!is_should_add && !is_first_max)
        is_overflow = bits_sub_mantisses(second_cpy, first_cpy, mantissa_new);

    if (is_overflow) {
        if (is_should_add && bits_is_positive(first_cpy)) code = 1;
        else if (is_should_add && bits_is_negative(first_cpy)) code = 2;
        else if (!is_should_add && bits_is_positive(first_cpy) && is_first_max) code = 1;
        else if (!is_should_add && bits_is_negative(first_cpy) && !is_first_max) code = 2;
    }

    if (code || (!code && is_zero_res)) bits_reset(res);
    else {
        bits_set_mantissa(res, mantissa_new);
        bits_set_exponent(res, bits_get_exponent(first_cpy));
        if (is_should_add) bits_set_sign(res, sign);
        if (!is_should_add && is_first_max)
            bits_set_sign(res, bits_get_sign(first_cpy));
        if(!is_should_add && !is_first_max)
            bits_set_sign(res, !bits_get_sign(first_cpy));
    }
    return code;
}
