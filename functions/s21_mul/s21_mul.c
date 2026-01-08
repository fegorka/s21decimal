#include <stdio.h> // TO DEL

#include "../../s21_decimal.h"
#include "../../utils/bits/bits.h"

static void multiply_bits(const s21_decimal *value_1,
                          const s21_decimal *value_2, uint64_t res[6]);
static void normalize_exponent(uint64_t res[6], int *exp, int *err);
static void set_result(s21_decimal *result, const uint64_t res[6], int exp,
                       int sign, int err);

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int err = 0;
  int exp = bits_get_exponent(value_1) + bits_get_exponent(value_2);
  int sign = bits_get_sign(value_1) ^ bits_get_sign(value_2);
  uint64_t res[6] = {0, 0, 0, 0, 0, 0};
  multiply_bits(&value_1, &value_2, res);

  // TO DEL
  if (exp > 28) {
      printf("\n--- DEBUG s21_mul START ---\n");
      printf("Initial Exp: %d (Too big, need normalization)\n", exp);
      printf("Mantissa before norm (lower 64 bits): %llu\n", res[0]);
  }
  // TO DEL

  if (exp > 28){
    normalize_exponent(res, &exp, &err);
  }
  if (res[3] > 0 || res[4] > 0 || res[5] > 0) {
    err = 1;
  }
  set_result(result, res, exp, sign, err);

  return err;
}

static void multiply_bits(const s21_decimal *value_1,
                          const s21_decimal *value_2, uint64_t res[6]) {
  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      uint64_t val1 = (uint64_t)(uint32_t)value_1->bits[i];
      uint64_t val2 = (uint64_t)(uint32_t)value_2->bits[j];
      uint64_t temp = res[i + j] + val1 * val2 + carry;
      res[i + j] = temp & 0xFFFFFFFF;
      carry = temp >> 32;
    }
    res[i + 3] += carry;
  }
}

static void normalize_exponent(uint64_t res[6], int *exp, int *err) {
  while (*exp > 28) {
    (*exp)--;
    uint64_t remainder = 0;

    // TO DEL DEBUG
    uint64_t prev_res0 = res[0];
    // TO DEL DEBUG

    for (int i = 5; i >= 0; i--) {
      uint64_t value = (remainder << 32) | res[i];
      res[i] = value / 10;
      remainder = value % 10;
    }

    // TO DEL DEBUG
    printf("Normalization step (exp -> %d):\n", *exp);
    printf("  Value was: %llu\n", prev_res0);
    printf("  Value became: %llu\n", res[0]);
    printf("  Dropped Remainder: %llu\n", remainder);
    if (remainder >= 5) {
        printf("  ALARM: Remainder is >= 5, but value stayed %llu (NO ROUND)\n", res[0]);
    }
    // TO DEL DEBUG
  }

  if (res[0] == 0 && res[1] == 0 && res[2] == 0 && res[3] == 0 && res[4] == 0 && res[5] == 0){
    *err= 2;
  }
  // TO DEL DEBUG
  printf("--- DEBUG s21_mul END ---\n\n");
  // TO DEL DEBUG
}

static void set_result(s21_decimal *result, const uint64_t res[6], int exp,
                       int sign, int err) {
  if (!err) {
    bits_reset(result);
    result->bits[0] = (int)(res[0] & 0xFFFFFFFF);
    result->bits[1] = (int)(res[1] & 0xFFFFFFFF);
    result->bits[2] = (int)(res[2] & 0xFFFFFFFF);
    bits_set_exponent(result, exp);
    bits_set_sign(result, sign);
  }
}