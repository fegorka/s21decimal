#include <check.h>
#include <limits.h>
#include <stdlib.h>

#include "../../s21_decimal.h"
#include "../../tests.h"
#include "../../utils/bits/bits.h"
#include "../../utils/decimal/decimal.h"

START_TEST(test_positive_integer) {
  int num = 100;
  s21_decimal dst = {0};

  const uint32_t man[3] = {num, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_negative_integer) {
  int num = -100;
  s21_decimal dst = {0};

  const uint32_t man[3] = {100, 0, 0};
  s21_decimal src = create_decimal(man, 0, 1);
  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_int_min_integer) {
  int num = -2147483647;
  s21_decimal dst = {0};

  const uint32_t man[3] = {-num, 0, 0};
  s21_decimal src = create_decimal(man, 0, 1);

  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_int_max_integer) {
  int num = 2147483647;
  s21_decimal dst = {0};

  const uint32_t man[3] = {num, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_null_ptr) {
  int src = 0;
  int error = s21_from_int_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_null_src) {
  int num = 0;
  s21_decimal dst = {0};

  const uint32_t man[3] = {num, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);

  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(dst, src), 1);
}
END_TEST

START_TEST(test_int_min_true) {
  int num = -2147483648;
  s21_decimal dst = {0};
  int error = s21_from_int_to_decimal(num, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(bits_get_sign(dst), 1);
  ck_assert_int_eq((uint32_t)dst.bits[0], 2147483648U);  // 2^31
}
END_TEST

Suite *int_to_decimal_s(void) {
  Suite *s = suite_create("int_to_decimal");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_positive_integer);
  tcase_add_test(tc_core, test_negative_integer);
  tcase_add_test(tc_core, test_int_min_integer);
  tcase_add_test(tc_core, test_int_max_integer);
  tcase_add_test(tc_core, test_null_ptr);
  tcase_add_test(tc_core, test_null_src);
  tcase_add_test(tc_core, test_int_min_true);
  suite_add_tcase(s, tc_core);
  return s;
}