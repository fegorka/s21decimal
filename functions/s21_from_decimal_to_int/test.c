#include <check.h>
#include <limits.h>
#include <stdlib.h>

#include "../../s21_decimal.h"
#include "../../tests.h"
#include "../../utils/bits/bits.h"

s21_decimal create_decimal(const uint32_t *mantissa, int exponent, int sign) {
  s21_decimal d = {0};
  bits_set_mantissa(&d, mantissa);
  bits_set_exponent(&d, exponent);
  bits_set_sign(&d, sign);
  return d;
}

// 1. Положительное число: 25.6 -> 25
START_TEST(test_positive_integer) {
  int dst;
  const uint32_t man[3] = {256, 0, 0};
  s21_decimal src = create_decimal(man, 1, 0);
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 25);
}
END_TEST

// 2. Отрицательное число: -25.6 -> -25
START_TEST(test_negative_integer) {
  int dst;
  const uint32_t man[3] = {256, 0, 0};
  s21_decimal src = create_decimal(man, 1, 1);
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -25);
}
END_TEST

// 3. Переполнение положительное: INT_MAX + 1
START_TEST(test_overflow_pos) {
  int dst;
  // 2147483648
  const uint32_t man[3] = {2147483648U, 0, 0};
  s21_decimal src = create_decimal(man, 0, 0);
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

// 4. Переполнение отрицательное: -(INT_MIN + 1) -> -2147483649
START_TEST(test_overflow_neg) {
  int dst;
  // 2147483649
  const uint32_t man[3] = {2147483649U, 0, 0};
  s21_decimal src = create_decimal(man, 0, 1);
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

// 5. Граничный случай: INT_MIN (-2147483648)
// Это число влезает в int, хотя по модулю оно равно 2147483648 (как unsigned)
START_TEST(test_int_min) {
  int dst;
  const uint32_t man[3] = {2147483648U, 0, 0};
  s21_decimal src = create_decimal(man, 0, 1);  // Знак минус
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, INT_MIN);
}
END_TEST

// 6. Null pointer check
START_TEST(test_null_ptr) {
  s21_decimal src = {0};
  int error = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

Suite *decimal_to_int_s(void) {
  Suite *s = suite_create("decimal_to_int");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_positive_integer);
  tcase_add_test(tc_core, test_negative_integer);
  tcase_add_test(tc_core, test_overflow_pos);
  tcase_add_test(tc_core, test_overflow_neg);
  tcase_add_test(tc_core, test_int_min);
  tcase_add_test(tc_core, test_null_ptr);
  suite_add_tcase(s, tc_core);
  return s;
}