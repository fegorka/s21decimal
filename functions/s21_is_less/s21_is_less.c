#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_is_less(s21_decimal first, s21_decimal second) {
    int res = 0;
    s21_decimal first_cpy, second_cpy, max;
    bool is_negative = bits_is_negative(first);

    if (bits_get_sign(first) != bits_get_sign(second)) {
        res = bits_get_sign(first) > bits_get_sign(second);
    } else {
        bits_copy(first, &first_cpy);
        bits_copy(second, &second_cpy);
        bits_compare_by_exponent(&first_cpy, &second_cpy);
        bits_max_of_mantissas(first_cpy, second_cpy, &max);
        res = !bits_is_same_mantissa(first_cpy, max);
        if (is_negative) res = !res;
    }
    return res;
}
