#include "s21_decimal.h"

int s21_compare_mantissa(s21_decimal d1, s21_decimal d2) {
  int result = 0;
  for (int i = 2; i >= 0 && result == 0; i--) {
    unsigned u1 = (unsigned)d1.bits[i], u2 = (unsigned)d2.bits[i];
    if (u1 > u2)
      result = 1;
    else if (u1 < u2)
      result = -1;
  }
  return result;
}

static int s21_compare_abs(s21_decimal a, s21_decimal b) {
  s21_int256 av, bv;
  s21_leveling(a, b, &av, &bv);
  int cmp = s21_int256_binary_compare(av, bv);
  if (cmp < 0) return -1;
  if (cmp > 0) return 1;
  return 0;
}

static int s21_compare_internal(s21_decimal d1, s21_decimal d2) {
  int z1 = s21_is_zero(d1), z2 = s21_is_zero(d2);
  if (z1 && z2) return 0;
  if (z1) return s21_decimal_get_sign(d2) ? 1 : -1;
  if (z2) return s21_decimal_get_sign(d1) ? -1 : 1;

  int s1 = s21_decimal_get_sign(d1), s2 = s21_decimal_get_sign(d2);
  if (s1 != s2) return s1 ? -1 : 1;

  int cmp = s21_compare_abs(d1, d2);
  return s1 ? -cmp : cmp;
}

int s21_is_equal(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) == 0;
}

int s21_is_not_equal(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) != 0;
}

int s21_is_less(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) < 0;
}

int s21_is_less_or_equal(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) <= 0;
}

int s21_is_greater(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) > 0;
}

int s21_is_greater_or_equal(s21_decimal d1, s21_decimal d2) {
  return s21_compare_internal(d1, d2) >= 0;
}