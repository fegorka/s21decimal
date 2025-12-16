#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(sub_simple) {
  s21_decimal val1 = {{10, 0, 0, 0}};
  s21_decimal val2 = {{3, 0, 0, 0}};
  s21_decimal res = {0};
  int code = s21_sub(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 7);
}
END_TEST

START_TEST(sub_negative_res) {
  s21_decimal val1 = {{5, 0, 0, 0}};
  s21_decimal val2 = {{10, 0, 0, 0}};
  s21_decimal res = {0};
  int code = s21_sub(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 5);
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(sub_with_minus) {
  // 10 - (-5) = 15
  s21_decimal val1 = {{10, 0, 0, 0}};
  s21_decimal val2 = {{5, 0, 0, 0}};
  bits_set_sign(&val2, 1);

  s21_decimal res = {0};
  int code = s21_sub(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 15);
}
END_TEST

START_TEST(sub_normalize) {
  // 2.5 - 0.5 = 2.0
  s21_decimal val1 = {{25, 0, 0, 0}};  // 2.5
  bits_set_exponent(&val1, 1);

  s21_decimal val2 = {{5, 0, 0, 0}};  // 0.5
  bits_set_exponent(&val2, 1);

  s21_decimal res = {0};
  int code = s21_sub(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 20);
  ck_assert_int_eq(bits_get_exponent(res), 1);
}
END_TEST

Suite *s21_sub_suite(void) {
  Suite *s = suite_create("s21_sub");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, sub_simple);
  tcase_add_test(tc, sub_negative_res);
  tcase_add_test(tc, sub_with_minus);
  tcase_add_test(tc, sub_normalize);
  suite_add_tcase(s, tc);
  return s;
}