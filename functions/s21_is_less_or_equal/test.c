#include <check.h>

#include "../../s21_decimal.h"
START_TEST(less_or_equal_test) {
  s21_decimal v1 = {{10, 0, 0, 0}};
  s21_decimal v2 = {{10, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less_or_equal(v1, v2), 1);
  v2.bits[0] = 11;
  ck_assert_int_eq(s21_is_less_or_equal(v1, v2), 1);
}
END_TEST
Suite *s21_is_less_or_equal_suite(void) {
  Suite *s = suite_create("s21_is_less_or_equal");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, less_or_equal_test);
  suite_add_tcase(s, tc);
  return s;
}