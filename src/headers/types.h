#ifndef TYPES_H
#define TYPES_H

typedef struct {
  int bits[4];
} s21_decimal;

typedef struct {
  s21_decimal decimals[2];
} s21_int256;

#define S21_MAX_UINT 4294967295U
#define S21_DECIMAL_MAX_POWER 28

#define S21_RESULT_OK 0
#define S21_RESULT_TOO_LARGE 1
#define S21_RESULT_TOO_SMALL 2
#define S21_RESULT_DIVISION_BY_ZERO 3

#define S21_CONVERSION_OK 0
#define S21_CONVERSION_ERROR 1

#define S21_TRUE 1
#define S21_FALSE 0

#endif
