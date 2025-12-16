#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

void set_dec(s21_decimal *val, int b0, int b1, int b2, int sign, int exp) {
  val->bits[0] = b0;
  val->bits[1] = b1;
  val->bits[2] = b2;
  val->bits[3] = 0;
  bits_set_sign(val, sign);
  bits_set_exponent(val, exp);
}

START_TEST(add_1) {
  s21_decimal val1 = {{15, 0, 0, 0}};
  s21_decimal val2 = {{15, 0, 0, 0}};
  s21_decimal res = {0};
  int code = s21_add(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 30);
}
END_TEST

START_TEST(add_diff_sign) {
  s21_decimal val1 = {{10, 0, 0, 0}};
  s21_decimal val2;
  set_dec(&val2, 20, 0, 0, 1, 0);  // -20
  s21_decimal res = {0};
  int code = s21_add(val1, val2, &res);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 10);
  ck_assert_int_eq(bits_get_sign(res), 1);  // -10
}
END_TEST

START_TEST(add_normalize) {
  s21_decimal val1, val2, res;
  set_dec(&val1, 15, 0, 0, 0, 1);  // 1.5
  set_dec(&val2, 5, 0, 0, 0, 2);   // 0.05
  int code = s21_add(val1, val2, &res);
  // 1.50 + 0.05 = 1.55
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res.bits[0], 155);
  ck_assert_int_eq(bits_get_exponent(res), 2);
}
END_TEST

START_TEST(add_overflow_pos) {
  s21_decimal val1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal val2 = {{1, 0, 0, 0}};
  s21_decimal res = {0};
  // MAX + 1 -> Inf
  int code = s21_add(val1, val2, &res);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(add_overflow_neg) {
  s21_decimal val1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  bits_set_sign(&val1, 1);
  s21_decimal val2 = {{1, 0, 0, 0}};
  bits_set_sign(&val2, 1);
  s21_decimal res = {0};
  // -MAX + -1 -> -Inf
  int code = s21_add(val1, val2, &res);
  ck_assert_int_eq(code, 2);
}
END_TEST

START_TEST(add_bank_rounding) {
  s21_decimal val1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  bits_set_exponent(&val1, 1);

  s21_decimal val2 = {{6, 0, 0, 0}};
  bits_set_exponent(&val2, 1);

  s21_decimal res = {0};
  int code = s21_add(val1, val2, &res);

  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

Suite *s21_add_suite(void) {
  Suite *s = suite_create("s21_add");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, add_1);
  tcase_add_test(tc, add_diff_sign);
  tcase_add_test(tc, add_normalize);
  tcase_add_test(tc, add_overflow_pos);
  tcase_add_test(tc, add_overflow_neg);
  tcase_add_test(tc, add_bank_rounding);
  suite_add_tcase(s, tc);
  return s;
}