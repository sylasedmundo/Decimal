#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include "helpers.h"
#include "types.h"

s21_decimal s21_int128_binary_addition(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_subtraction(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_multiplication(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_division(s21_decimal d1, s21_decimal d2,
                                       s21_decimal *remainder);
s21_int256 s21_create_int256_from_decimal(s21_decimal decimal);
s21_int256 s21_int256_binary_addition(s21_int256 d1, s21_int256 d2);
void s21_leveling(s21_decimal value_1, s21_decimal value_2, s21_int256 *result1,
                  s21_int256 *result2);
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

#endif
