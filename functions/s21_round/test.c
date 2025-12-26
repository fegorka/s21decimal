#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(round_down) {
  s21_decimal a = {{14, 0, 0, 0}};
  bits_set_exponent(&a, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_round(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 1);
  ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(round_up) {
  s21_decimal a = {{15, 0, 0, 0}};
  bits_set_exponent(&a, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_round(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 2);
}
END_TEST

START_TEST(round_fraction_big_exp) {
  s21_decimal a = {{123456, 0, 0, 0}};
  bits_set_exponent(&a, 3);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_round(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(round_negative) {
  s21_decimal a = {{16, 0, 0, 0}};
  bits_set_exponent(&a, 1);
  bits_set_sign(&a, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_round(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
  ck_assert_int_eq(res.bits[0], 2);
}
END_TEST

START_TEST(round_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_round(a, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(round_carry) {
  s21_decimal v1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0, 0}};
  bits_set_exponent(&v1, 1);
  v1.bits[0] = 0xFFFFFFFF;

  s21_decimal res = {0};
  s21_round(v1, &res);

  ck_assert_int_eq((uint32_t)res.bits[0], 0);
  ck_assert_int_eq((uint32_t)res.bits[1], 0);
  ck_assert_int_eq((uint32_t)res.bits[2], 1);
}
END_TEST

Suite *s21_round_suite(void) {
  Suite *s = suite_create("s21_round");
  TCase *tc = tcase_create("round_core");

  tcase_add_test(tc, round_down);
  tcase_add_test(tc, round_up);
  tcase_add_test(tc, round_fraction_big_exp);
  tcase_add_test(tc, round_negative);
  tcase_add_test(tc, round_zero);
  tcase_add_test(tc, round_carry);

  suite_add_tcase(s, tc);
  return s;
}
