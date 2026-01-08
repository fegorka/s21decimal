#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(floor_positive_fraction) {
  s21_decimal a = {{19, 0, 0, 0}};
  bits_set_exponent(&a, 1);  // 1.9
  s21_decimal res = {{0, 0, 0, 0}};
  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 1);
}
END_TEST

START_TEST(floor_negative_fraction) {
  s21_decimal a = {{19, 0, 0, 0}};
  bits_set_exponent(&a, 1);
  bits_set_sign(&a, 1);  // - 1.9
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 2);
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(floor_integer) {
  s21_decimal a = {{42, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 42);
}
END_TEST

START_TEST(floor_negative_integer) {
  s21_decimal a = {{42, 0, 0, 0}};
  bits_set_sign(&a, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 42);
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(floor_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(floor_positive_fraction_multi_exp) {
  s21_decimal a = {{12345, 0, 0, 0}};
  bits_set_exponent(&a, 3);  // 12.345
  s21_decimal res = {{0}};
  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 12);
  ck_assert_int_eq(bits_get_exponent(res), 0);  // wait for exp 0
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(floor_negative_fraction_multi_exp) {
  s21_decimal a = {{12345, 0, 0, 0}};
  bits_set_exponent(&a, 3);
  bits_set_sign(&a, 1);  // -12.345
  s21_decimal res = {{0}};
  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 13);            // floor(-12.345) = -13
  ck_assert_int_eq(bits_get_exponent(res), 0);  // wait for exp 0
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(floor_zero_with_exp) {
  s21_decimal a = {{0, 0, 0, 0}};
  bits_set_exponent(&a, 5);  // 0.00000
  s21_decimal res = {{0}};
  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(floor_negative_loss_precision) {
  s21_decimal a = {{12005, 0, 0, 0}};
  bits_set_exponent(&a, 3);  // 12.005
  bits_set_sign(&a, 1);      // -12.005
  s21_decimal res = {{0}};

  // floor(-12.005) => -13
  int err = s21_floor(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
  ck_assert_int_eq(res.bits[0], 13);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

Suite *s21_floor_suite(void) {
  Suite *s = suite_create("s21_floor");
  TCase *tc = tcase_create("floor_core");

  tcase_add_test(tc, floor_positive_fraction);
  tcase_add_test(tc, floor_negative_fraction);
  tcase_add_test(tc, floor_integer);
  tcase_add_test(tc, floor_negative_integer);
  tcase_add_test(tc, floor_zero);

  tcase_add_test(tc, floor_positive_fraction_multi_exp);
  tcase_add_test(tc, floor_zero_with_exp);
  tcase_add_test(tc, floor_negative_fraction_multi_exp);

  tcase_add_test(tc, floor_negative_loss_precision);

  suite_add_tcase(s, tc);
  return s;
}