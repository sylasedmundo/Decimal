#ifndef BINARY_H
#define BINARY_H

#include "types.h"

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

#endif