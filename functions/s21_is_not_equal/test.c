#include <check.h>

#include "../../s21_decimal.h"
START_TEST(not_equal_simple) {
  s21_decimal v1 = {{10, 0, 0, 0}};
  s21_decimal v2 = {{20, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(v1, v2), 1);
}
END_TEST
Suite *s21_is_not_equal_suite(void) {
  Suite *s = suite_create("s21_is_not_equal");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, not_equal_simple);
  suite_add_tcase(s, tc);
  return s;
}