#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

typedef struct {
    int bits[4];
} s21_decimal;

int s21_add(s21_decimal first, s21_decimal second, s21_decimal *result);
int s21_is_equal(s21_decimal first, s21_decimal second);
int s21_is_greater(s21_decimal first, s21_decimal second);
int s21_is_greater_or_equal(s21_decimal first, s21_decimal second);
int s21_is_less(s21_decimal first, s21_decimal second);
int s21_is_less_or_equal(s21_decimal first, s21_decimal second);
int s21_is_not_equal(s21_decimal first, s21_decimal second);
int s21_sub(s21_decimal first, s21_decimal second, s21_decimal *result);

#endif
