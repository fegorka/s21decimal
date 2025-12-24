#include <check.h>
#include <limits.h>
#include <stdlib.h>

#include "../../s21_decimal.h"
#include "../../tests.h"
#include "../../utils/bits/bits.h"
#include "../../utils/decimal/decimal.h"

START_TEST(test_null) {
  float dst = 0;
  const uint32_t man[3] = {0, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0);
}
END_TEST

START_TEST(test_positive_float) {
  float dst = 0;
  const uint32_t man[3] = {12345, 0, 0};
  s21_decimal src = create_decimal(man, 3, 0);
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 12.345);
}
END_TEST

START_TEST(test_negative_float) {
  float dst = 0;
  const uint32_t man[3] = {12345, 0, 0};
  s21_decimal src = create_decimal(man, 3, 1);
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -12.345);
}
END_TEST

START_TEST(test_little_float) {
  float dst = 0;
  const uint32_t man[3] = {3, 0, 0};
  s21_decimal src = create_decimal(man, 27, 0);
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.000000000000000000000000003);
}
END_TEST

START_TEST(test_big_float) {
  float dst = 0;
  const uint32_t man[3] = {1234567890, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 1234567890);
}
END_TEST

Suite *decimal_to_float_s(void) {
  Suite *s = suite_create("decimal_to_float");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_null);
  tcase_add_test(tc_core, test_positive_float);
  tcase_add_test(tc_core, test_negative_float);
  tcase_add_test(tc_core, test_little_float);
  tcase_add_test(tc_core, test_big_float);
  suite_add_tcase(s, tc_core);
  return s;
}