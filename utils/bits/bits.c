#include "bits.h"

int bits_get_sign(const s21_decimal num) {
    return (num.bits[3] >> 31) & 1;
}

int bits_get_exponent(const s21_decimal num) {
    return (num.bits[3] >> 16) & BITS_MASK_8;
}

void bits_get_mantissa(const s21_decimal num, uint32_t mantissa[3]) {
    assert(mantissa);
    for(int i = 0; i < 3; i++) mantissa[i] = (uint32_t)num.bits[i];
}

void bits_set_mantissa(s21_decimal *num, const uint32_t mantissa[3]) {
    assert(num && mantissa);
    for(int i = 0; i < 3; i++) num->bits[i] = mantissa[i];
}

void bits_set_sign(s21_decimal *num, int sign) {
    assert(num && sign >= 0 && sign <= 1);
    num->bits[3] = (num->bits[3] & ~BITS_MASK_SIGN) | ((sign & BITS_MASK_1) << 31);
}

void bits_set_exponent(s21_decimal *num, int exponent) {
    assert(num && exponent >= 0 && exponent <= 28);
    num->bits[3] = (num->bits[3] & BITS_MASK_EXPONENT) | ((exponent & BITS_MASK_8) << 16);
}

bool bits_multiply_ten(s21_decimal *num){
    uint64_t remainder = 0;
    for (int i = 0; i < 3; i++) {
        uint64_t temp = (uint64_t)(unsigned int)num->bits[i] * 10 + remainder;
        num->bits[i] = (int)(temp & BITS_MASK_UNIT);
        remainder = temp >> 32;
    }
    return remainder > 0;
}


int bits_divide_ten(s21_decimal *num) {
    uint64_t remainder = 0;
    for (int i = 2; i >= 0; i--) {
        uint64_t current = (unsigned int)num->bits[i];
        uint64_t full = current + (remainder << 32);
        uint64_t quotient = full / 10;
        remainder = full % 10;
        num->bits[i] = (int)quotient;
    }
    return (int)remainder;
}

bool bits_add_mantisses(const s21_decimal first, const s21_decimal second, uint32_t res[3]){
    uint64_t remainder = 0;
    for (int i = 0; i < 3; i++) {
        uint64_t temp;
        uint64_t first_u = (uint64_t)(unsigned int)first.bits[i];
        uint64_t second_u = (uint64_t)(unsigned int)second.bits[i];
        temp = first_u + second_u + remainder;
        res[i] = (uint32_t)(temp & BITS_MASK_UNIT);
        remainder = temp >> 32;
    }
    return remainder > 0;
}

bool bits_sub_mantisses(const s21_decimal first, const s21_decimal second, uint32_t res[3]) {
    uint64_t remainder = 0;
    for (int i = 0; i < 3; i++) {
        uint64_t first_u = (uint64_t)(unsigned int)first.bits[i];
        uint64_t second_u = (uint64_t)(unsigned int)second.bits[i];
        uint64_t current_second = second_u + remainder;

        if (first_u < current_second) {
            res[i] = (uint32_t)((first_u + BITS_BASE_UNIT_32) - current_second);
            remainder = 1;
        } else {
            res[i] = (uint32_t)(first_u - current_second);
            remainder = 0;
        }
    }
    return remainder > 0;
}

void bits_to_positive(s21_decimal *num){
    bits_set_sign(num, 0);
}

void bits_to_negative(s21_decimal *num){
    bits_set_sign(num, 1);
}

void bits_copy(const s21_decimal src, s21_decimal *dest) {
    *dest = src;
}

void bits_reset(s21_decimal *num){
    for (int i = 0; i < 4; i++) num->bits[i] = 0;
}

bool bits_max_of_mantissas(const s21_decimal first, const s21_decimal second, s21_decimal *res) {
    int i = 2;
    bool is_equal = bits_is_same_mantissa(first, second);
    bool is_first_max = false;
    bool is_found_difference = false;

    uint32_t first_mantissa[3], second_mantissa[3];
    bits_get_mantissa(first, first_mantissa);
    bits_get_mantissa(second, second_mantissa);

    while (i >= 0 && !is_equal && !is_found_difference) {
        if (first_mantissa[i] != second_mantissa[i]) {
            is_first_max = (first_mantissa[i] > second_mantissa[i]);
            is_found_difference = true;
        }
        i--;
    }

    if (is_equal) *res = first;
    if (!is_equal && is_first_max) *res = first;
    if (!is_equal && !is_first_max) *res = second;
    return is_equal;
}

bool bits_normalize_up(s21_decimal *num){
    bool is_overflow = bits_multiply_ten(num);
    int exponent = bits_get_exponent(*num);
    if(!is_overflow && exponent < 28) bits_set_exponent(num, exponent + 1);
    return is_overflow;
}

bool bits_normalize_down(s21_decimal *num){
    int exponent = bits_get_exponent(*num);
    bool is_underflow = exponent <= 0;
    if(!is_underflow) bits_divide_ten(num);
    if(!is_underflow) bits_set_exponent(num, exponent - 1);
    return is_underflow;
}

void bits_compare_by_exponent(s21_decimal *first, s21_decimal *second){
    while(bits_get_exponent(*first) < bits_get_exponent(*second))
        bits_normalize_up(first);
    while(bits_get_exponent(*second) < bits_get_exponent(*first))
        bits_normalize_up(second);
}

bool bits_is_same_exponent(const s21_decimal first, const s21_decimal second) {
    return bits_get_exponent(first) == bits_get_exponent(second);
}

bool bits_is_same_mantissa(const s21_decimal first, const s21_decimal second) {
    bool is_same = true;
    uint32_t first_mantissa[3], second_mantissa[3];
    bits_get_mantissa(first, first_mantissa);
    bits_get_mantissa(second, second_mantissa);
    for (int i = 0; i < 3 && first_mantissa[i] != second_mantissa[i]; i++)
        is_same = false;
    return is_same;
}

bool bits_is_positive(const s21_decimal num) {
    return bits_get_sign(num) == 0;
}

bool bits_is_negative(const s21_decimal num) {
   return !bits_is_positive(num);
}

bool bits_is_same_sign(const s21_decimal first_num, const s21_decimal second_num) {
    return bits_get_sign(first_num) == bits_get_sign(second_num);
}










