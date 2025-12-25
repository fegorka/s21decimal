#ifndef TESTS_H
#define TESTS_H
#include <check.h>

#include "s21_decimal.h"

Suite *s21_add_suite(void);
Suite *s21_sub_suite(void);
Suite *s21_is_equal_suite(void);
Suite *s21_is_not_equal_suite(void);
Suite *s21_is_less_suite(void);
Suite *s21_is_less_or_equal_suite(void);
Suite *s21_is_greater_suite(void);
Suite *s21_is_greater_or_equal_suite(void);
Suite *s21_div_suite(void);
Suite *s21_mul_suite(void);
Suite *s21_floor_suite(void);
Suite *s21_negate_suite(void);
Suite *s21_round_suite(void);
Suite *s21_truncate_suite(void);

extern Suite *decimal_to_int_s(void);
extern Suite *int_to_decimal_s(void);
extern Suite *float_to_decimal_s(void);
extern Suite *decimal_to_float_s(void);

#endif