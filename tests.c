#include "tests.h"

int main(void) {
  int failed = 0;
  Suite *s21_decimal_suite[] = {s21_add_suite(),
                                s21_sub_suite(),
                                s21_is_equal_suite(),
                                s21_is_not_equal_suite(),
                                s21_is_less_suite(),
                                s21_is_less_or_equal_suite(),
                                s21_is_greater_suite(),
                                s21_is_greater_or_equal_suite(),
                                s21_div_suite(),
                                s21_mul_suite(),
                                s21_floor_suite(),
                                s21_negate_suite(),
                                s21_round_suite(),
                                s21_truncate_suite(),
                                decimal_to_int_s(),  // Твой тест конвертера
                                decimal_to_float_s(),
                                int_to_decimal_s(), 
                                float_to_decimal_s(),
                                NULL};

  for (int i = 0; s21_decimal_suite[i] != NULL; i++) {
    SRunner *sr = srunner_create(s21_decimal_suite[i]);
    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);
    failed += srunner_ntests_failed(sr);
    srunner_free(sr);
  }

  return (failed == 0) ? 0 : 1;
}