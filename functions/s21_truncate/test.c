#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(truncate_integer) {
  s21_decimal a = {{123, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 123);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(truncate_fraction) {
  s21_decimal a = {{1234, 0, 0, 0}};
  bits_set_exponent(&a, 2);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 12);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(truncate_negative) {
  s21_decimal a = {{9876, 0, 0, 0}};
  bits_set_exponent(&a, 2);
  bits_set_sign(&a, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 98);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(truncate_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(truncate_big_exp) {
  s21_decimal a = {{123456, 0, 0, 0}};
  bits_set_exponent(&a, 3);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 123);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(truncate_positive_large_exp) {
  s21_decimal a = {{9876543, 0, 0, 0}};
  bits_set_exponent(&a, 4);  // 987.6543
  s21_decimal res = {{0}};
  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 987);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(truncate_negative_large_exp) {
  s21_decimal a = {{9876543, 0, 0, 0}};
  bits_set_exponent(&a, 4);
  bits_set_sign(&a, 1);  // -987.6543
  s21_decimal res = {{0}};
  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 987);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(truncate_decimal_zero_exp) {
  s21_decimal a = {{123, 0, 0, 0}};
  s21_decimal res = {{0}};
  int err = s21_truncate(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 123);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

Suite *s21_truncate_suite(void) {
  Suite *s = suite_create("s21_truncate");
  TCase *tc = tcase_create("truncate_core");

  tcase_add_test(tc, truncate_integer);
  tcase_add_test(tc, truncate_fraction);
  tcase_add_test(tc, truncate_negative);
  tcase_add_test(tc, truncate_zero);
  tcase_add_test(tc, truncate_big_exp);

  tcase_add_test(tc, truncate_positive_large_exp);
  tcase_add_test(tc, truncate_negative_large_exp);
  tcase_add_test(tc, truncate_decimal_zero_exp);

  suite_add_tcase(s, tc);
  return s;
}
