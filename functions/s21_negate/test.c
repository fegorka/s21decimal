#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(negate_positive) {
    s21_decimal a, res;
    bits_set(&a, 123, 0, 0, 0);

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(negate_negative) {
    s21_decimal a, res;
    bits_set(&a, 123, 0, 0, 0x80000000);

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 0);
    ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(negate_zero) {
    s21_decimal a, res;
    bits_set(&a, 0, 0, 0, 0);

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
    ck_assert_int_eq(bits_get_sign(res), 1); // допустимо: -0
}
END_TEST

START_TEST(negate_fraction) {
    s21_decimal a, res;
    bits_set(&a, 12345, 0, 0, 196608); // 0.12345

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(bits_get_exponent(res), 3);
    ck_assert_int_eq(res.bits[0], 12345);
}
END_TEST

Suite *negate_suite(void) {
    Suite *s = suite_create("s21_negate");
    TCase *tc = tcase_create("negate_core");

    tcase_add_test(tc, negate_positive);
    tcase_add_test(tc, negate_negative);
    tcase_add_test(tc, negate_zero);
    tcase_add_test(tc, negate_fraction);

    suite_add_tcase(s, tc);
    return s;
}
