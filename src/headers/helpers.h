#ifndef HELPERS_H
#define HELPERS_H

#include "types.h"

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
int s21_get_sign(s21_decimal value);
void s21_set_sign(s21_decimal *value, int sign);
int s21_get_power(s21_decimal value);
void s21_set_power(s21_decimal *value, int power);
int s21_get_bit(s21_decimal value, int index);
void s21_set_bit_value(s21_decimal *value, int index, int bit);
void s21_clear_decimal(s21_decimal *decimal);
s21_decimal s21_decimal_get_zero(void);
s21_decimal s21_decimal_get_one(void);
s21_decimal s21_decimal_get_ten(void);
int s21_is_zero(s21_decimal value);
s21_decimal s21_decimal_get_max(void);
s21_decimal s21_decimal_get_min(void);
int s21_get_highest_bit(s21_decimal value);
s21_decimal s21_left_shift(s21_decimal value, int shift);
s21_decimal s21_right_shift(s21_decimal value, int shift);
s21_decimal s21_binary_add(s21_decimal d1, s21_decimal d2);
s21_decimal s21_binary_sub(s21_decimal d1, s21_decimal d2);
s21_decimal s21_multiply_by_10(s21_decimal value);
s21_decimal s21_divide_by_10(s21_decimal value, s21_decimal *remainder);

int s21_compare_mantissa(s21_decimal value_1, s21_decimal value_2);
void s21_decimal_set_bit_value(s21_decimal *value, int index, int bit);
int s21_int128_binary_equal_zero(s21_decimal decimal);
int s21_int256_binary_compare(s21_int256 d1, s21_int256 d2);
void s21_leveling(s21_decimal value_1, s21_decimal value_2, s21_int256 *result1,
                  s21_int256 *result2);
#endif
