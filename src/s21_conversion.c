#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int error = S21_CONVERSION_OK;
  if (dst == NULL) {
    error = S21_CONVERSION_ERROR;
  }
  if (error == S21_CONVERSION_OK) {
    dst->bits[0] = 0;
    dst->bits[1] = 0;
    dst->bits[2] = 0;
    dst->bits[3] = 0;
    int sign = 0;
    unsigned value;
    if (src < 0) {
      sign = 1;
      value = (src == INT_MIN) ? ((unsigned)INT_MAX + 1) : (unsigned)(-src);
    } else {
      value = (unsigned)src;
    }
    dst->bits[0] = (int)value;
    s21_decimal_set_sign(dst, sign);
  }
  return error;
}

static int s21_check_int_range(unsigned val, int sign, int *dst) {
  int error = S21_CONVERSION_ERROR;
  if (sign == 0 && val <= (unsigned)INT_MAX) {
    *dst = (int)val;
    error = S21_CONVERSION_OK;
  } else if (sign == 1 && val <= (unsigned)INT_MAX + 1) {
    *dst = (val == (unsigned)INT_MAX + 1) ? INT_MIN : -(int)val;
    error = S21_CONVERSION_OK;
  }
  return error;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int error = S21_CONVERSION_ERROR;
  if (dst != NULL) {
    s21_decimal trunc;
    s21_truncate(src, &trunc);
    if (trunc.bits[1] == 0 && trunc.bits[2] == 0) {
      error = s21_check_int_range((unsigned)trunc.bits[0],
                                  s21_decimal_get_sign(trunc), dst);
    }
  }
  return error;
}

s21_decimal s21_decimal_get_from_char(char c) {
  s21_decimal r = {{c - '0', 0, 0, 0}};
  return r;
}

int s21_get_float_exp_from_string(const char *str) {
  int exp = 0;
  char *e = strchr(str, 'e');
  if (e == NULL) e = strchr(str, 'E');
  if (e != NULL) {
    char *end = NULL;
    long tmp = strtol(e + 1, &end, 10);
    if (end != e + 1) exp = (int)tmp;
  }
  return exp;
}

static void s21_parse_digit(s21_decimal *r, char c, int *pt, int *aft) {
  if (c >= '0' && c <= '9') {
    *r = s21_int128_binary_multiplication(*r, s21_decimal_get_ten());
    *r = s21_int128_binary_addition(*r, s21_decimal_get_from_char(c));
    if (*pt) (*aft)++;
  } else if (c == '.') {
    *pt = 1;
  }
}

static void s21_parse_mantissa(char *str, s21_decimal *r, int *aft, int *exp) {
  int pt = 0;
  *aft = 0;
  *exp = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == 'e' || str[i] == 'E') {
      char *end = NULL;
      long tmp = strtol(str + i + 1, &end, 10);
      *exp = (end != str + i + 1) ? (int)tmp : 0;
      break;
    }
    s21_parse_digit(r, str[i], &pt, aft);
  }
}

s21_decimal s21_float_string_to_decimal(char *str) {
  s21_decimal r = s21_decimal_get_zero();
  int aft = 0, exp = 0;
  s21_parse_mantissa(str, &r, &aft, &exp);
  int power = aft - exp;
  s21_decimal ten = s21_decimal_get_ten(), rem;
  while (power < 0 && !s21_int128_binary_equal_zero(r)) {
    r = s21_int128_binary_multiplication(r, ten);
    power++;
  }
  while (power > S21_DECIMAL_MAX_POWER && !s21_int128_binary_equal_zero(r)) {
    r = s21_int128_binary_division(r, ten, &rem);
    power--;
  }
  if (power >= 0 && power <= S21_DECIMAL_MAX_POWER) {
    s21_decimal_set_power(&r, power);
  }
  return r;
}

static int s21_check_float_range(float src) {
  if (isinf(src) || isnan(src)) return 0;
  float a = fabsf(src);
  if (a > 7.9228162514264337593543950335e28f) return 0;
  if (a != 0.0f && a < 1e-28f) return 0;
  return 1;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int error = S21_CONVERSION_ERROR;
  if (dst != NULL) {
    dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;
    if (src == 0.0f) {
      error = S21_CONVERSION_OK;
    } else if (s21_check_float_range(src)) {
      int sign = (src < 0) ? 1 : 0;
      char buf[64];
      snprintf(buf, sizeof(buf), "%.6e", fabsf(src));
      *dst = s21_float_string_to_decimal(buf);
      s21_decimal_set_sign(dst, sign);
      error = S21_CONVERSION_OK;
    }
  }
  return error;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int error = S21_CONVERSION_ERROR;
  if (dst != NULL) {
    double val = 0.0;
    for (int i = 0; i < 96; i++) {
      if (s21_decimal_is_set_bit(src, i)) val += pow(2.0, i);
    }
    int power = s21_decimal_get_power(src);
    for (int i = 0; i < power; i++) val /= 10.0;
    if (s21_decimal_get_sign(src)) val = -val;
    *dst = (float)val;
    error = S21_CONVERSION_OK;
  }
  return error;
}