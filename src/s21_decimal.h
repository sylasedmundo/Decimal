#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "headers/arithmetic.h"
#include "headers/binary.h"
#include "headers/comparison.h"
#include "headers/conversion.h"
#include "headers/helpers.h"
#include "headers/other.h"
#include "headers/types.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

int s21_decimal_get_sign(s21_decimal decimal);
void s21_decimal_set_sign(s21_decimal *decimal, int sign);
int s21_decimal_get_power(s21_decimal decimal);
void s21_decimal_set_power(s21_decimal *decimal, int power);
int s21_decimal_get_empty1(s21_decimal decimal);
int s21_decimal_get_empty2(s21_decimal decimal);
int s21_is_correct_decimal(s21_decimal decimal);
int s21_decimal_even(s21_decimal value);
s21_decimal s21_create_decimal_from_array(int data1, int data2, int data3,
                                          int data4);
s21_decimal s21_create_decimal_from_data(int sign, int power, int data1,
                                         int data2, int data3);
int s21_decimal_set_bits_from_string(int *bits, const char *str);
s21_decimal s21_create_decimal_from_strings(const char *str1, const char *str2,
                                            const char *str3, const char *str4);
int s21_can_multiply_by_10(s21_decimal value);
s21_decimal s21_bank_round_divide_by_10(s21_decimal value);

int s21_is_set_bit(int number, int index);
int s21_set_bit(int number, int index);
int s21_reset_bit(int number, int index);
int s21_decimal_is_set_bit(s21_decimal decimal, int index);
s21_decimal s21_decimal_set_bit(s21_decimal decimal, int index);
int s21_decimal_get_not_zero_bit(s21_decimal decimal);
int s21_int128_binary_equal_zero(s21_decimal decimal);
int s21_int128_binary_compare(s21_decimal d1, s21_decimal d2);
int s21_int256_binary_compare(s21_int256 d1, s21_int256 d2);
s21_decimal s21_int128_binary_and(s21_decimal decimal1, s21_decimal decimal2);
s21_decimal s21_int128_binary_xor(s21_decimal decimal1, s21_decimal decimal2);
s21_decimal s21_int128_binary_not(s21_decimal decimal);
s21_decimal s21_int128_binary_shift_left_one(s21_decimal decimal);
s21_decimal s21_int128_binary_shift_right_one(s21_decimal decimal);
s21_decimal s21_int128_binary_shift_left(s21_decimal decimal, int shift);
s21_decimal s21_int128_binary_shift_right(s21_decimal decimal, int shift);
s21_int256 s21_int256_binary_shift_left(s21_int256 decimal, int shift);
s21_int256 s21_int256_binary_shift_right(s21_int256 decimal, int shift);

s21_decimal s21_int128_binary_addition(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_subtraction(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_multiplication(s21_decimal d1, s21_decimal d2);
s21_decimal s21_int128_binary_division(s21_decimal d1, s21_decimal d2,
                                       s21_decimal *remainder);
s21_int256 s21_create_int256_from_decimal(s21_decimal decimal);
s21_int256 s21_int256_binary_addition(s21_int256 d1, s21_int256 d2);
void s21_leveling(s21_decimal value_1, s21_decimal value_2, s21_int256 *result1,
                  s21_int256 *result2);

s21_decimal s21_decimal_get_from_char(char c);
int s21_get_float_exp_from_string(const char *str);
s21_decimal s21_float_string_to_decimal(char *str);

int s21_is_less_handle(s21_decimal value_1, s21_decimal value_2);

#endif
