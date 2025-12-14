#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(round_down) {
    s21_decimal a, res;
    bits_set(&a, 14, 0, 0, 65536); // 1.4

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 1);
    ck_assert_int_eq(bits_get_exponent(res), 0);
}
END_TEST

START_TEST(round_up) {
    s21_decimal a, res;
    bits_set(&a, 15, 0, 0, 65536); // 1.5

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 2);
}
END_TEST

START_TEST(round_fraction_big_exp) {
    s21_decimal a, res;
    bits_set(&a, 123456, 0, 0, 196608); // 123.456

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 123);
}
END_TEST

START_TEST(round_negative) {
    s21_decimal a, res;
    bits_set(&a, 16, 0, 0, 0x80010000); // -1.6

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(bits_get_sign(res), 1);
    ck_assert_int_eq(res.bits[0], 2);
}
END_TEST

START_TEST(round_zero) {
    s21_decimal a, res;
    bits_set(&a, 0, 0, 0, 0);

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(round_overflow) {
    s21_decimal a, res;
    bits_set(&a, MAX_INT, MAX_INT, 0, 65536); // очень большое

    int err = s21_round(a, &res);

    ck_assert_int_eq(err, 1);
}
END_TEST

Suite *round_suite(void) {
    Suite *s = suite_create("s21_round");
    TCase *tc = tcase_create("round_core");

    tcase_add_test(tc, round_down);
    tcase_add_test(tc, round_up);
    tcase_add_test(tc, round_fraction_big_exp);
    tcase_add_test(tc, round_negative);
    tcase_add_test(tc, round_zero);
    tcase_add_test(tc, round_overflow);

    suite_add_tcase(s, tc);
    return s;
}
