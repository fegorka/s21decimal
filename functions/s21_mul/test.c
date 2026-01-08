#include <check.h>

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(mul_simple_ints) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 50);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(mul_by_zero) {
  s21_decimal a = {{12345, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(mul_fraction) {
  s21_decimal a = {{15, 0, 0, 0}};
  bits_set_exponent(&a, 1);  // 1.5
  s21_decimal b = {{2, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 30);
  ck_assert_int_eq(bits_get_exponent(res), 1);
}
END_TEST

START_TEST(mul_two_fractions) {
  s21_decimal a = {{125, 0, 0, 0}};
  bits_set_exponent(&a, 2);
  s21_decimal b = {{16, 0, 0, 0}};
  bits_set_exponent(&b, 2);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(res.bits[0], 2000);
  ck_assert_int_eq(bits_get_exponent(res), 4);
}
END_TEST

START_TEST(mul_signs) {
  s21_decimal a = {{123, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  bits_set_sign(&b, 1);
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(bits_get_sign(res), 1);
  ck_assert_int_eq(res.bits[0], 615);
}
END_TEST

START_TEST(mul_overflow) {
  s21_decimal a = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal b = {{2, 0, 0, 0}};
  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(mul_exp_over_28_scale_down) {
  s21_decimal a = {{1000000, 0, 0, 0}};
  s21_decimal b = {{1000000, 0, 0, 0}};

  bits_set_exponent(&a, 20);
  bits_set_exponent(&b, 20);

  s21_decimal res = {{0, 0, 0, 0}};

  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);

  ck_assert_int_eq(res.bits[0], 1);
  ck_assert_int_eq(res.bits[1], 0);
  ck_assert_int_eq(res.bits[2], 0);

  ck_assert_int_eq(bits_get_exponent(res), 28);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(mul_overflow_large_mantissas) {
  s21_decimal a = {{0xFFFFFFFF, 0, 0, 0}};  // 2^32 - 1
  s21_decimal b = {{0xFFFFFFFF, 0, 0, 0}};  // 2^32 - 1
  s21_decimal res = {{0}};
  // (2^32-1) * (2^32-1) = 2^64 - 2*2^32 + 1
  // bits[0] and bits[1] for res
  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);
  // 0xFFFFFFFE00000001
  // bits[0] = 0x00000001
  // bits[1] = 0xFFFFFFFE
  ck_assert_uint_eq(res.bits[0], 1);
  ck_assert_uint_eq((unsigned int)res.bits[1], 0xFFFFFFFE);
  ck_assert_uint_eq(res.bits[2], 0);
  ck_assert_int_eq(bits_get_exponent(res), 0);
  ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(mul_overflow_with_exponent) {
  s21_decimal a = {
      {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};  // max decimal value
  bits_set_exponent(&a, 10);                     // exp 10
  s21_decimal b = {{10, 0, 0, 0}};               // value 10
  s21_decimal res = {{0}};

  // max_decimal * 10
  int err = s21_mul(a, b, &res);

  // max_decimal * 10 > max_decimal
  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(mul_check_rounding_logic) {
  // 4 * 10^-14
  s21_decimal a = {{4, 0, 0, 0}};
  bits_set_exponent(&a, 14);

  // 4 * 10^-15
  s21_decimal b = {{4, 0, 0, 0}};
  bits_set_exponent(&b, 15);

  s21_decimal res = {{0}};

  // wait for 16 * 10^-29 -> (div 10) -> 1.6 * 10^-28
  // round -> 2 * 10^-28
  int err = s21_mul(a, b, &res);

  ck_assert_int_eq(err, 0);

  // if no round -> 1   if round -> 2
  ck_assert_int_eq(res.bits[0], 2);
  ck_assert_int_eq(bits_get_exponent(res), 28);
}
END_TEST

Suite *s21_mul_suite(void) {
  Suite *s = suite_create("s21_mul");
  TCase *tc = tcase_create("mul_core");

  tcase_add_test(tc, mul_simple_ints);
  tcase_add_test(tc, mul_by_zero);
  tcase_add_test(tc, mul_fraction);
  tcase_add_test(tc, mul_two_fractions);
  tcase_add_test(tc, mul_signs);
  tcase_add_test(tc, mul_overflow);
  tcase_add_test(tc, mul_exp_over_28_scale_down);

  tcase_add_test(tc, mul_overflow_large_mantissas);
  tcase_add_test(tc, mul_overflow_with_exponent);

  tcase_add_test(tc, mul_check_rounding_logic);

  suite_add_tcase(s, tc);
  return s;
}
