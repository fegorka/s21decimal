#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(negate_positive) {
    s21_decimal a = {{123, 0, 0, 0}};
    s21_decimal res = {{0, 0, 0, 0}};

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(negate_negative) {
    s21_decimal a = {{123, 0, 0, 0}};
    bits_set_sign(&a, 1);
    s21_decimal res = {{0, 0, 0, 0}};

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 0);
    ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(negate_zero) {
    s21_decimal a = {{0, 0, 0, 0}};
    s21_decimal res = {{0, 0, 0, 0}};

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
    ck_assert_int_eq(bits_get_sign(res), 1); // допустимо: -0
}
END_TEST

START_TEST(negate_fraction) {
    s21_decimal a = {{12345, 0, 0, 0}};
    bits_set_exponent(&a, 3);
    s21_decimal res = {{0, 0, 0, 0}};

    int err = s21_negate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(bits_get_exponent(res), 3);
    ck_assert_int_eq(res.bits[0], 12345);
}
END_TEST

Suite *s21_negate_suite(void) {
    Suite *s = suite_create("s21_negate");
    TCase *tc = tcase_create("negate_core");

    tcase_add_test(tc, negate_positive);
    tcase_add_test(tc, negate_negative);
    tcase_add_test(tc, negate_zero);
    tcase_add_test(tc, negate_fraction);

    suite_add_tcase(s, tc);
    return s;
}
