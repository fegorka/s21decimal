#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

int s21_is_equal(s21_decimal first, s21_decimal second) {
    int res = 0;
    bool is_do = true;
    s21_decimal first_cpy, second_cpy;
    bool first_is_zero = (first.bits[0] == 0 && first.bits[1] == 0 && first.bits[2] == 0);
    bool second_is_zero = (second.bits[0] == 0 && second.bits[1] == 0 && second.bits[2] == 0);
    if (first_is_zero && second_is_zero) res = 1;
    if (first_is_zero && second_is_zero) is_do = false;
    if (bits_get_sign(first) != bits_get_sign(second)) is_do = false;
    if (is_do) bits_copy(first, &first_cpy);
    if (is_do) bits_copy(second, &second_cpy);
    if (is_do) bits_compare_by_exponent(&first_cpy, &second_cpy);
    if (is_do) res = bits_is_same_mantissa(first_cpy, second_cpy);
    return res;
}
