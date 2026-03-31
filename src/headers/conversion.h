#ifndef CONVERSION_H
#define CONVERSION_H

#include "helpers.h"
#include "types.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
s21_decimal s21_decimal_get_from_char(char c);
int s21_get_float_exp_from_string(const char *str);
s21_decimal s21_float_string_to_decimal(char *str);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

#endif
