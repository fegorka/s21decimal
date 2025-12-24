#include <check.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../../s21_decimal.h"
#include "../../tests.h"
#include "../../utils/bits/bits.h"
#include "../../utils/decimal/decimal.h"

START_TEST(test_positive) {
  float num = 2.6;
  s21_decimal dst = {0};

  const uint32_t man[3] = {26, 0, 0};
  s21_decimal src = create_decimal(man, 1, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_negative) {
  float num = -2.0;
  s21_decimal dst = {0};

  const uint32_t man[3] = {20, 0, 0};
  s21_decimal src = create_decimal(man, 1, 1);
  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_greater_7_digit) {
  float num = 2.6666669;
  s21_decimal dst = {0};

  const uint32_t man[3] = {2666667, 0, 0};
  s21_decimal src = create_decimal(man, 6, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_alotof_nulls) {
  float num = 2.00000;
  s21_decimal dst = {0};

  const uint32_t man[3] = {20, 0, 0};
  s21_decimal src = create_decimal(man, 1, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_null) {
  float num = 0.000;
  s21_decimal dst = {0};

  const uint32_t man[3] = {0, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_very_small_num) {
  float num = 0.0000000000000000000000000000000007f;
  s21_decimal dst = {0};

  const uint32_t man[3] = {0, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_bank) {
  float num = 2.5;
  s21_decimal dst = {0};

  const uint32_t man[3] = {25, 0, 0};
  s21_decimal src = create_decimal(man, 1, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_bank2) {
  float num = 1234567.5;
  s21_decimal dst = {0};

  const uint32_t man[3] = {1234568, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_float_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

Suite* float_to_decimal_s(void) {
  Suite* s = suite_create("float_to_decimal");
  TCase* tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_positive);
  tcase_add_test(tc_core, test_negative);
  tcase_add_test(tc_core, test_null);
  tcase_add_test(tc_core, test_alotof_nulls);
  tcase_add_test(tc_core, test_greater_7_digit);
  tcase_add_test(tc_core, test_very_small_num);
  tcase_add_test(tc_core, test_bank);
  tcase_add_test(tc_core, test_bank2);
  suite_add_tcase(s, tc_core);
  return s;
}