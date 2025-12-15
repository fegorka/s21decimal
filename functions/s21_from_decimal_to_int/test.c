#include <check.h>
#include "../../s21_decimal.h" 
#include <stdlib.h>
#include "../../utils/bits/bits.h"
#include "../../tests.h"

s21_decimal create_decimal(const uint32_t *mantissa, int exponent, int sign) {
    s21_decimal d = {0};
    bits_set_mantissa(&d, mantissa);
    //s21_decimal d = {{1234, 1, 0}};
    bits_set_exponent(&d, exponent);
    bits_set_sign(&d, sign);
    return d;
}

START_TEST(test_positive_integer) {
    int dst;
    const uint32_t man[3] = {256, 0, 0};

    s21_decimal src = create_decimal(man, 1, 0);  // 5.0
    int error = s21_from_decimal_to_int(src, &dst);
    ck_assert_int_eq(error, 0);
    ck_assert_int_eq(dst, 25);
}
END_TEST

START_TEST(test_overflow) {
    int dst;
    const uint32_t full[3] = {0x80000000, 0, 0};
    s21_decimal src = create_decimal(full + 10LL, 0, 0);  // 2147483648 (переполнение)
    int error = s21_from_decimal_to_int(src, &dst);
    ck_assert_int_eq(error, 1);
}
END_TEST

Suite *decimal_to_int_s(void) {
    Suite *s = suite_create("decimal_to_int");
    TCase *tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_positive_integer);
    tcase_add_test(tc_core, test_overflow);
    suite_add_tcase(s, tc_core);
    return s;
}