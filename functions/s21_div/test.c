#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(div_simple) {
    s21_decimal a, b, res;
    bits_set(&a, 10, 0, 0, 0);
    bits_set(&b, 2, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 5);
}
END_TEST

START_TEST(div_fraction) {
    s21_decimal a, b, res;
    bits_set(&a, 1, 0, 0, 0);
    bits_set(&b, 3, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_ne(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(div_zero_numerator) {
    s21_decimal a, b, res;
    bits_set(&a, 0, 0, 0, 0);
    bits_set(&b, 5, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(div_by_zero) {
    s21_decimal a, b, res;
    bits_set(&a, 10, 0, 0, 0);
    bits_set(&b, 0, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert_int_eq(err, 3);
}
END_TEST

START_TEST(div_signs) {
    s21_decimal a, b, res;
    bits_set(&a, 100, 0, 0, 0x80000000);
    bits_set(&b, 25, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(res.bits[0], 4);
}
END_TEST

START_TEST(div_underflow) {
    s21_decimal a, b, res;
    bits_set(&a, 1, 0, 0, 0);
    bits_set(&b, 1000000000, 0, 0, 0);

    int err = s21_div(a, b, &res);

    ck_assert(err == 0 || err == 2);
}
END_TEST

Suite *div_suite(void) {
    Suite *s = suite_create("s21_div");
    TCase *tc = tcase_create("div_core");

    tcase_add_test(tc, div_simple);
    tcase_add_test(tc, div_fraction);
    tcase_add_test(tc, div_zero_numerator);
    tcase_add_test(tc, div_by_zero);
    tcase_add_test(tc, div_signs);
    tcase_add_test(tc, div_underflow);

    suite_add_tcase(s, tc);
    return s;
}
