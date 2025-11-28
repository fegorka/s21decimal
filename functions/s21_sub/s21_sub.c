#include "../../s21_decimal.h"
#include "../../utils/decimal/decimal.h"

int s21_sub(s21_decimal first, s21_decimal second, s21_decimal *result) {
    return decimal_add_sub(first, second, result, SUB);
}
