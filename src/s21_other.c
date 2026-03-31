#include "s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    *result = value;
    int power = s21_get_power(value);
    int sign = s21_get_sign(value);
    s21_set_sign(result, 0);
    s21_set_power(result, 0);
    for (int i = 0; i < power; i++) {
      *result = s21_divide_by_10(*result, NULL);
    }
    s21_set_sign(result, sign);
  }
  return error;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    *result = value;
    s21_set_sign(result, !s21_get_sign(value));
  }
  return error;
}

static int s21_has_frac(s21_decimal value, int power) {
  s21_decimal temp = value;
  temp.bits[3] = 0;
  int found = 0;
  for (int i = 0; i < power && found == 0; i++) {
    s21_decimal rem;
    temp = s21_divide_by_10(temp, &rem);
    if (rem.bits[0] != 0) found = 1;
  }
  return found;
}

int s21_floor(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    int sign = s21_get_sign(value);
    int power = s21_get_power(value);
    s21_truncate(value, result);
    if (sign == 1 && power > 0 && s21_has_frac(value, power)) {
      s21_decimal temp = *result;
      s21_set_sign(&temp, 0);
      temp = s21_binary_add(temp, s21_decimal_get_one());
      s21_set_sign(&temp, 1);
      *result = temp;
    }
  }
  return error;
}

static void s21_get_round_data(s21_decimal v, int power, s21_decimal *q,
                               int *first, int *rest) {
  *q = v;
  *first = 0;
  *rest = 0;
  for (int i = 0; i < power - 1; i++) {
    s21_decimal rem;
    *q = s21_divide_by_10(*q, &rem);
    if (rem.bits[0] != 0) *rest = 1;
  }
  if (power > 0) {
    s21_decimal rem;
    *q = s21_divide_by_10(*q, &rem);
    *first = rem.bits[0];
  }
}

static int s21_round_up_needed(int first, int rest, int odd) {
  return (first > 5) || (first == 5 && (rest || odd));
}

int s21_round(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    int sign = s21_get_sign(value);
    int power = s21_get_power(value);
    if (power == 0) {
      *result = value;
    } else {
      s21_decimal abs_v = value;
      s21_set_sign(&abs_v, 0);
      s21_set_power(&abs_v, 0);
      s21_decimal q;
      int first = 0, rest = 0;
      s21_get_round_data(abs_v, power, &q, &first, &rest);
      if (s21_round_up_needed(first, rest, q.bits[0] & 1)) {
        q = s21_binary_add(q, s21_decimal_get_one());
      }
      *result = q;
      s21_set_sign(result, sign);
    }
  }
  return error;
}