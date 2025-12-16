#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(less_simple) {
  s21_decimal v1 = {{10, 0, 0, 0}};
  s21_decimal v2 = {{15, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less(v1, v2), 1);
}
END_TEST

START_TEST(less_neg) {
  s21_decimal v1 = {{10, 0, 0, 0}};
  bits_set_sign(&v1, 1);  // -10
  s21_decimal v2 = {{5, 0, 0, 0}};
  bits_set_sign(&v2, 1);  // -5
  // -10 < -5
  ck_assert_int_eq(s21_is_less(v1, v2), 1);
}
END_TEST

START_TEST(less_scale) {
  s21_decimal v1 = {{15, 0, 0, 0}};  // 1.5
  bits_set_exponent(&v1, 1);
  s21_decimal v2 = {{16, 0, 0, 0}};  // 1.6
  bits_set_exponent(&v2, 1);
  ck_assert_int_eq(s21_is_less(v1, v2), 1);
}
END_TEST

Suite *s21_is_less_suite(void) {
  Suite *s = suite_create("s21_is_less");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, less_simple);
  tcase_add_test(tc, less_neg);
  tcase_add_test(tc, less_scale);
  suite_add_tcase(s, tc);
  return s;
}