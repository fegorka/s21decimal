#ifndef DECIMAL_H
#define DECIMAL_H

#include "../../s21_decimal.h"
#include "../bits/bits.h"

int decimal_add_sub(s21_decimal first, s21_decimal second, s21_decimal *res,
                    decimal_add_sub_t type);

#endif