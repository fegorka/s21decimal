#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

static void multiply_bits(const s21_decimal *value_1, const s21_decimal *value_2, 
                         uint64_t res[5], uint64_t *remainder);
static void normalize_exponent(uint64_t res[5], uint64_t *remainder, int *exp);
static void set_result(s21_decimal *result, const uint64_t res[5], 
                       int exp, int sign, int err);

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    int err = 0;
    int exp = bits_get_exponent(value_1) + bits_get_exponent(value_2); 
    int sign = bits_get_sign(value_1) ^ bits_get_sign(value_2);
    uint64_t remainder = 0;
    uint64_t res[5] = {0, 0, 0, 0, 0};
    multiply_bits(&value_1, &value_2, res, &remainder);
    normalize_exponent(res, &remainder, &exp);
    if (res[3] > 0 || res[4] > 0) {
        err = 1;
    }
    set_result(result, res, exp, sign, err);
    
    return err;
}

static void multiply_bits(const s21_decimal *value_1, const s21_decimal *value_2, 
                         uint64_t res[5], uint64_t *remainder) {
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            int k = i + j;
            if (*remainder) {
                res[k] += *remainder;
                *remainder = 0;
            }
            uint64_t temp = (uint64_t)value_1->bits[i] * (uint64_t)value_2->bits[j];
            res[k] += temp;
            if(res[k] > MAX_INT && *remainder) {
                *remainder = res[k] >> 32;
                res[k] = res[k] & 0xFFFFFFFF;
            } else if (res[k] < MAX_INT && *remainder) {
                res[k] += *remainder;
                *remainder = 0;
            }
            while (res[k] > MAX_INT) {
                *remainder = res[k] >> 32;
                res[k] = res[k] & 0xFFFFFFFF;
            }
        }
    }
}

static void normalize_exponent(uint64_t res[5], uint64_t *remainder, int *exp) {
    while (*exp > 28) {
        (*exp)--;
        uint64_t remainder_1 = *remainder;
        *remainder = 0;
        for (int i = 2; i >= 0; i--) {
            uint64_t value = (remainder_1 << 32) | res[i];
            uint64_t qout = value / 10;
            while (qout > MAX_INT) {
                qout -= MAX_INT;
                if(i == 2) {
                    (*remainder)++;
                } else {
                    res[i + 1]++;
                }
            }
            remainder_1 = value % 10;
            res[i] = qout;
        }
    }
}

static void set_result(s21_decimal *result, const uint64_t res[5], 
                       int exp, int sign, int err) {
    if (!err) {
        if ((res[0] | res[1] | res[2]) != 0) {
            bits_set_exponent(result, exp); 
        } else {
            bits_set_exponent(result, 0);
        }
        bits_set_sign(result, sign);
        for (int i = 0; i < 3; i++) {
            result->bits[i] = (int)(res[i] & BITS_MASK_UNIT);
        }
    }
}