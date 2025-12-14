#include <check.h>
#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

START_TEST(floor_positive_fraction) {
    s21_decimal a, res;
    bits_set(&a, 19, 0, 0, 65536); // 1.9

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 1);
}
END_TEST

START_TEST(floor_negative_fraction) {
    s21_decimal a, res;
    bits_set(&a, 19, 0, 0, 0x80010000); // -1.9

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 2);
    ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(floor_integer) {
    s21_decimal a, res;
    bits_set(&a, 42, 0, 0, 0);

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 42);
}
END_TEST

START_TEST(floor_negative_integer) {
    s21_decimal a, res;
    bits_set(&a, 42, 0, 0, 0x80000000);

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 42);
    ck_assert_int_eq(bits_get_sign(res), 1);
}
END_TEST

START_TEST(floor_zero) {
    s21_decimal a, res;
    bits_set(&a, 0, 0, 0, 0);

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 0);
    ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(floor_overflow) {
    s21_decimal a, res;
    bits_set(&a, MAX_INT, MAX_INT, 0, 0x80010000); // большое отрицательное

    int err = s21_floor(a, &res);

    ck_assert_int_eq(err, 1);
}
END_TEST

Suite *floor_suite(void) {
    Suite *s = suite_create("s21_floor");
    TCase *tc = tcase_create("floor_core");

    tcase_add_test(tc, floor_positive_fraction);
    tcase_add_test(tc, floor_negative_fraction);
    tcase_add_test(tc, floor_integer);
    tcase_add_test(tc, floor_negative_integer);
    tcase_add_test(tc, floor_zero);
    tcase_add_test(tc, floor_overflow);

    suite_add_tcase(s, tc);
    return s;
}
