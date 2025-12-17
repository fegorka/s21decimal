#ifndef BITS_H
#define BITS_H

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "../../s21_decimal.h"

#define BITS_MASK_EXPONENT 0x8000FFFFU
#define BITS_MASK_SIGN 0x80000000
#define BITS_MASK_UNIT 0xFFFFFFFFU
#define BITS_BASE_UNIT_32 0x100000000ULL
#define BITS_MASK_8 0xFFU
#define BITS_MASK_1 1
#define MAX_INT 4294967295
#define DIV_MASK 0x7FFFFFFF

typedef enum { ADD, SUB } decimal_add_sub_t;

int bits_get_sign(const s21_decimal num);
int bits_get_exponent(const s21_decimal num);
void bits_get_mantissa(const s21_decimal num, uint32_t mantissa[3]);

void bits_set_mantissa(s21_decimal *num, const uint32_t mantissa[3]);
void bits_set_sign(s21_decimal *num, int sign);
void bits_set_exponent(s21_decimal *num, int exponent);

bool bits_multiply_ten(s21_decimal *num);
int bits_divide_ten(s21_decimal *num);

bool bits_add_mantisses(const s21_decimal first, const s21_decimal second,
                        uint32_t res[3]);
bool bits_sub_mantisses(const s21_decimal first, const s21_decimal second,
                        uint32_t res[3]);

void bits_to_positive(s21_decimal *num);
void bits_to_negative(s21_decimal *num);

void bits_copy(const s21_decimal src, s21_decimal *dest);
void bits_reset(s21_decimal *num);

bool bits_max_of_mantissas(const s21_decimal first, const s21_decimal second,
                           s21_decimal *res);
bool bits_normalize_up(s21_decimal *num);
bool bits_normalize_down(s21_decimal *num);
bool bits_bank_rounding(s21_decimal *num, int remainder);
void bits_compare_by_exponent(s21_decimal *first, s21_decimal *second);

bool bits_is_same_exponent(const s21_decimal first, const s21_decimal second);
bool bits_is_same_mantissa(const s21_decimal first, const s21_decimal second);
bool bits_is_positive(const s21_decimal num);
bool bits_is_negative(const s21_decimal num);
bool bits_is_same_sign(const s21_decimal first_num,
                       const s21_decimal second_num);

#endif