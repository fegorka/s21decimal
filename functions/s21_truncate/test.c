#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(truncate_integer) {
    s21_decimal a, res;
    bits_set(&a, 123, 0, 0, 0);

    int err = s21_truncate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 123);
    ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(truncate_fraction) {
    s21_decimal a, res;
    bits_set(&a, 1234, 0, 0, 131072); // 12.34

    int err = s21_truncate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 12);
    ck_assert_int_eq(bits_get_exponent(res), 1);
}
END_TEST

START_TEST(truncate_negative) {
    s21_decimal a, res;
    bits_set(&a, 9876, 0, 0, 0x80020000); // -98.76

    int err = s21_truncate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 98);
    ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(truncate_zero) {
    s21_decimal a, res;
    bits_set(&a, 0, 0, 0, 0);

    int err = s21_truncate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(truncate_big_exp) {
    s21_decimal a, res;
    bits_set(&a, 123456, 0, 0, 196608); // exp = 3

    int err = s21_truncate(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 123);
    ck_assert_int_eq(bits_get_exponent(res), 2);
}
END_TEST

Suite *truncate_suite(void) {
    Suite *s = suite_create("s21_truncate");
    TCase *tc = tcase_create("truncate_core");

    tcase_add_test(tc, truncate_integer);
    tcase_add_test(tc, truncate_fraction);
    tcase_add_test(tc, truncate_negative);
    tcase_add_test(tc, truncate_zero);
    tcase_add_test(tc, truncate_big_exp);

    suite_add_tcase(s, tc);
    return s;
}
