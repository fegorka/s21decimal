#include <check.h>

#include "../../s21_decimal.h"

START_TEST(greater_simple) {
  s21_decimal v1 = {{20, 0, 0, 0}};
  s21_decimal v2 = {{10, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(v1, v2), 1);
}
END_TEST

START_TEST(equal) {
  s21_decimal v1 = {{10, 0, 0, 0}};
  s21_decimal v2 = {{10, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(v1, v2), 0);
}
END_TEST

Suite *s21_is_greater_suite(void) {
  Suite *s = suite_create("s21_is_greater");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, greater_simple);
  tcase_add_test(tc, equal);
  suite_add_tcase(s, tc);
  return s;
}