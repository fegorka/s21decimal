#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(mul_simple_ints) {
    s21_decimal a, b, res;
    bits_set(&a, 10, 0, 0, 0);
    bits_set(&b, 5, 0, 0, 0);

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 50);
    ck_assert_int_eq(bits_get_exponent(res), 0);
    ck_assert_int_eq(bits_get_sign(res), 0);
}
END_TEST

START_TEST(mul_by_zero) {
    s21_decimal a, b, res;
    bits_set(&a, 12345, 0, 0, 0);
    bits_set(&b, 0, 0, 0, 0);

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(mul_fraction) {
    s21_decimal a, b, res;
    bits_set(&a, 15, 0, 0, 65536); // 0.15
    bits_set(&b, 2, 0, 0, 0);     // 2

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 30);
    ck_assert_int_eq(bits_get_exponent(res), 2);
}
END_TEST

START_TEST(mul_two_fractions) {
    s21_decimal a, b, res;
    bits_set(&a, 125, 0, 0, 131072); // 1.25
    bits_set(&b, 16, 0, 0, 65536);   // 0.16

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 200);
    ck_assert_int_eq(bits_get_exponent(res), 2);
}
END_TEST

START_TEST(mul_signs) {
    s21_decimal a, b, res;
    bits_set(&a, 123, 0, 0, 0);
    bits_set(&b, 5, 0, 0, 0x80000000);

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(res.bits[0], 615);
}
END_TEST

START_TEST(mul_overflow) {
    s21_decimal a, b, res;
    bits_set(&a, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    bits_set(&b, 2, 0, 0, 0);

    int err = s21_mul(a, b, &res);

    ck_assert_int_eq(err, 1);
}
END_TEST

Suite *mul_suite(void) {
    Suite *s = suite_create("s21_mul");
    TCase *tc = tcase_create("mul_core");

    tcase_add_test(tc, mul_simple_ints);
    tcase_add_test(tc, mul_by_zero);
    tcase_add_test(tc, mul_fraction);
    tcase_add_test(tc, mul_two_fractions);
    tcase_add_test(tc, mul_signs);
    tcase_add_test(tc, mul_overflow);

    suite_add_tcase(s, tc);
    return s;
}
