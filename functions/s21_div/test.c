#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(div_simple) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{2, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 5);
}
END_TEST

START_TEST(div_fraction) {
  s21_decimal a = {{1, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_ne(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(div_zero_numerator) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(div_by_zero) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 3);
}
END_TEST

START_TEST(div_signs) {
  s21_decimal a = {{100, 0, 0, 0}};
  bits_set_sign(&a, 1);
  s21_decimal b = {{25, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
  ck_assert_int_eq(res.bits[0], 4);
}
END_TEST

START_TEST(div_underflow) {
  s21_decimal a = {{1, 0, 0, 0}};
  s21_decimal b = {{1, 0, 1, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_div(a, b, &res);

  ck_assert(err == 0 || err == 2);
}
END_TEST

START_TEST(div_exp_eq_29_floor) {
  s21_decimal a = {{9, 0, 0, 0}};
  s21_decimal b = {{10, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  bits_set_exponent(&a, 28);

  int err = s21_div(a, b, &res);

  ck_assert_int_eq(err, 0);

  ck_assert_int_eq(bits_get_exponent(res), 28);

  ck_assert_int_ne(res.bits[0] | res.bits[1] | res.bits[2], 0);
}
END_TEST

START_TEST(div_precision_loss_large_exp) {
  s21_decimal a = {{1, 0, 0, 0}};
  bits_set_exponent(&a, 28);       // 0.00...01 (28 zeros)
  s21_decimal b = {{3, 0, 0, 0}};  // 3
  s21_decimal res = {{0}};

  int err = s21_div(a, b, &res);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_exponent(res), 28);
  if (err == 0) {
    ck_assert_uint_ne(res.bits[0] | res.bits[1] | res.bits[2], 0);
  }
}
END_TEST

START_TEST(div_negative_numbers_fractional) {
  s21_decimal a = {{100, 0, 0, 0}};
  bits_set_sign(&a, 1);             // -100
  s21_decimal b = {{30, 0, 0, 0}};  // 30
  s21_decimal res = {{0}};

  // -100 / 30 = -3.333...
  int err = s21_div(a, b, &res);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_sign(res), 1);

  ck_assert_int_ne(bits_get_exponent(res), 0);
  ck_assert_uint_ne(res.bits[0] | res.bits[1] | res.bits[2], 0);
}
END_TEST

START_TEST(div_result_exponent_max) {
  s21_decimal a = {{1, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal res = {{0}};

  // 1 / 3 = 0.333...
  int err = s21_div(a, b, &res);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_exponent(res), 28);
  ck_assert_uint_ne(res.bits[0] | res.bits[1] | res.bits[2], 0);
}
END_TEST

Suite *s21_div_suite(void) {
  Suite *s = suite_create("s21_div");
  TCase *tc = tcase_create("div_core");

  tcase_add_test(tc, div_simple);
  tcase_add_test(tc, div_fraction);
  tcase_add_test(tc, div_zero_numerator);
  tcase_add_test(tc, div_by_zero);
  tcase_add_test(tc, div_signs);
  tcase_add_test(tc, div_underflow);
  tcase_add_test(tc, div_exp_eq_29_floor);

  tcase_add_test(tc, div_precision_loss_large_exp);
  tcase_add_test(tc, div_negative_numbers_fractional);
  tcase_add_test(tc, div_result_exponent_max);

  suite_add_tcase(s, tc);
  return s;
}
