#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(eq_simple) {
  s21_decimal v1 = {{123, 0, 0, 0}};
  s21_decimal v2 = {{123, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(v1, v2), 1);
}
END_TEST

START_TEST(eq_with_scale) {
  // 1.0 == 1.00
  s21_decimal v1 = {{10, 0, 0, 0}};
  bits_set_exponent(&v1, 1);
  s21_decimal v2 = {{100, 0, 0, 0}};
  bits_set_exponent(&v2, 2);
  ck_assert_int_eq(s21_is_equal(v1, v2), 1);
}
END_TEST

START_TEST(eq_zero) {
  s21_decimal v1 = {0};
  s21_decimal v2 = {0};
  bits_set_sign(&v2, 1);  // -0
  // +0 == -0
  ck_assert_int_eq(s21_is_equal(v1, v2), 1);
}
END_TEST

Suite *s21_is_equal_suite(void) {
  Suite *s = suite_create("s21_is_equal");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, eq_simple);
  tcase_add_test(tc, eq_with_scale);
  tcase_add_test(tc, eq_zero);
  suite_add_tcase(s, tc);
  return s;
}