#include "s21_decimal.h"

static s21_int256 s21_int256_div_10(s21_int256 value, int *remainder) {
  s21_int256 result;
  result.decimals[0] = s21_decimal_get_zero();
  result.decimals[1] = s21_decimal_get_zero();

  s21_decimal current = s21_decimal_get_zero();
  s21_decimal ten = s21_decimal_get_ten();

  for (int i = 191; i >= 0; i--) {
    current = s21_left_shift(current, 1);
    int bit = (i >= 96) ? s21_get_bit(value.decimals[1], i - 96)
                        : s21_get_bit(value.decimals[0], i);
    if (bit) {
      current.bits[0] |= 1;
    }
    if (s21_int128_binary_compare(current, ten) >= 0) {
      current = s21_binary_sub(current, ten);
      if (i >= 96) {
        s21_set_bit_value(&result.decimals[1], i - 96, 1);
      } else {
        s21_set_bit_value(&result.decimals[0], i, 1);
      }
    }
  }
  if (remainder != NULL) {
    *remainder = current.bits[0];
  }
  return result;
}

static s21_int256 s21_int256_add(s21_int256 a, s21_int256 b) {
  s21_int256 result;
  result.decimals[0] = s21_binary_add(a.decimals[0], b.decimals[0]);
  int carry = 0;
  if (s21_int128_binary_compare(result.decimals[0], a.decimals[0]) < 0) {
    carry = 1;
  }
  result.decimals[1] = s21_binary_add(a.decimals[1], b.decimals[1]);
  if (carry) {
    result.decimals[1] =
        s21_binary_add(result.decimals[1], s21_decimal_get_one());
  }
  return result;
}

static void s21_equalize_powers(s21_decimal *m1, s21_decimal *m2, int *p1,
                                int *p2) {
  while (*p1 < *p2) {
    if (s21_can_multiply_by_10(*m1)) {
      *m1 = s21_multiply_by_10(*m1);
      (*p1)++;
    } else {
      *m2 = s21_bank_round_divide_by_10(*m2);
      (*p2)--;
    }
  }
  while (*p2 < *p1) {
    if (s21_can_multiply_by_10(*m2)) {
      *m2 = s21_multiply_by_10(*m2);
      (*p2)++;
    } else {
      *m1 = s21_bank_round_divide_by_10(*m1);
      (*p1)--;
    }
  }
}

static int s21_add_same_sign(s21_decimal *m1, s21_decimal *m2, int *rp,
                             int sign, s21_decimal *result) {
  s21_decimal max_val = s21_decimal_get_max();
  s21_decimal space = s21_binary_sub(max_val, *m1);
  int error = 0;
  while (s21_int128_binary_compare(*m2, space) > 0 && error == 0) {
    if (*rp <= 0) {
      error = sign ? 2 : 1;
    } else {
      *m1 = s21_bank_round_divide_by_10(*m1);
      *m2 = s21_bank_round_divide_by_10(*m2);
      (*rp)--;
      space = s21_binary_sub(max_val, *m1);
    }
  }
  if (error == 0) {
    *result = s21_binary_add(*m1, *m2);
    s21_set_power(result, *rp);
    s21_set_sign(result, sign);
  }
  return error;
}

static void s21_add_diff_sign(s21_decimal m1, s21_decimal m2, int s1, int s2,
                              int rp, s21_decimal *result) {
  int cmp = s21_int128_binary_compare(m1, m2);
  if (cmp > 0) {
    *result = s21_binary_sub(m1, m2);
    s21_set_sign(result, s1);
  } else if (cmp < 0) {
    *result = s21_binary_sub(m2, m1);
    s21_set_sign(result, s2);
  } else {
    s21_clear_decimal(result);
  }
  s21_set_power(result, rp);
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    s21_clear_decimal(result);
    int s1 = s21_get_sign(value_1), s2 = s21_get_sign(value_2);
    int p1 = s21_get_power(value_1), p2 = s21_get_power(value_2);
    s21_decimal m1 = value_1, m2 = value_2;
    m1.bits[3] = 0;
    m2.bits[3] = 0;
    s21_equalize_powers(&m1, &m2, &p1, &p2);
    int rp = p1;
    if (s1 == s2) {
      error = s21_add_same_sign(&m1, &m2, &rp, s1, result);
    } else {
      s21_add_diff_sign(m1, m2, s1, s2, rp, result);
    }
  }
  return error;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal neg = value_2;
  s21_set_sign(&neg, !s21_get_sign(value_2));
  return s21_add(value_1, neg, result);
}

static s21_int256 s21_mul_compute(s21_decimal m1, s21_decimal m2) {
  s21_int256 acc = {{s21_decimal_get_zero(), s21_decimal_get_zero()}};
  s21_int256 wide = {{m1, s21_decimal_get_zero()}};
  for (int i = 0; i < 96; i++) {
    if (s21_get_bit(m2, i)) {
      s21_int256 shifted = s21_int256_binary_shift_left(wide, i);
      acc = s21_int256_add(acc, shifted);
    }
  }
  return acc;
}

static int s21_mul_need_norm(s21_int256 acc) {
  s21_decimal max_val = s21_decimal_get_max();
  return !s21_is_zero(acc.decimals[1]) ||
         s21_int128_binary_compare(acc.decimals[0], max_val) > 0;
}

static int s21_mul_normalize(s21_int256 *acc, int *power, int sign) {
  int error = 0;
  while (s21_mul_need_norm(*acc) && error == 0) {
    if (*power <= 0) {
      error = sign ? 2 : 1;
    } else {
      int rem = 0;
      *acc = s21_int256_div_10(*acc, &rem);
      int odd = acc->decimals[0].bits[0] & 1;
      if (rem > 5 || (rem == 5 && odd)) {
        acc->decimals[0] =
            s21_binary_add(acc->decimals[0], s21_decimal_get_one());
      }
      (*power)--;
    }
  }
  return error;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  }
  if (error == 0) {
    s21_clear_decimal(result);
    s21_decimal m1 = value_1, m2 = value_2;
    m1.bits[3] = 0;
    m2.bits[3] = 0;
    if (s21_is_zero(m1) || s21_is_zero(m2)) {
      s21_clear_decimal(result);
    } else {
      int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
      int power = s21_get_power(value_1) + s21_get_power(value_2);
      s21_int256 acc = s21_mul_compute(m1, m2);
      error = s21_mul_normalize(&acc, &power, sign);
      if (error == 0 && power > 28) {
        error = sign ? 2 : 1;
      }
      if (error == 0) {
        *result = acc.decimals[0];
        s21_set_power(result, power);
        s21_set_sign(result, sign);
      }
    }
  }
  return error;
}

static void s21_div_refine(s21_decimal *q, s21_decimal *r, s21_decimal d,
                           int *p) {
  int cont = 1;
  while (!s21_is_zero(*r) && *p < 28 && cont) {
    int can = s21_can_multiply_by_10(*q) && s21_can_multiply_by_10(*r);
    if (can) {
      *q = s21_multiply_by_10(*q);
      *r = s21_multiply_by_10(*r);
      (*p)++;
      s21_decimal extra, nr;
      extra = s21_int128_binary_division(*r, d, &nr);
      *q = s21_binary_add(*q, extra);
      *r = nr;
    } else {
      cont = 0;
    }
  }
}

static void s21_div_round(s21_decimal *q, s21_decimal r, s21_decimal d) {
  if (!s21_is_zero(r)) {
    s21_decimal dr = s21_left_shift(r, 1);
    int cmp = s21_int128_binary_compare(dr, d);
    int odd = q->bits[0] & 1;
    if (cmp > 0 || (cmp == 0 && odd)) {
      *q = s21_binary_add(*q, s21_decimal_get_one());
    }
  }
}

static int s21_div_fix_power(s21_decimal *q, int *p, int sign) {
  int error = 0;
  while (*p < 0 && error == 0) {
    if (s21_can_multiply_by_10(*q)) {
      *q = s21_multiply_by_10(*q);
      (*p)++;
    } else {
      error = sign ? 2 : 1;
    }
  }
  s21_decimal max_val = s21_decimal_get_max();
  while (s21_int128_binary_compare(*q, max_val) > 0 && error == 0) {
    if (*p <= 0) {
      error = sign ? 2 : 1;
    } else {
      *q = s21_bank_round_divide_by_10(*q);
      (*p)--;
    }
  }
  return error;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  if (result == NULL) {
    error = 1;
  } else if (s21_is_zero(value_2)) {
    error = 3;
  }
  if (error == 0) {
    s21_clear_decimal(result);
    s21_decimal m1 = value_1, m2 = value_2;
    m1.bits[3] = 0;
    m2.bits[3] = 0;
    if (s21_is_zero(m1)) {
      s21_clear_decimal(result);
    } else {
      int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
      int power = s21_get_power(value_1) - s21_get_power(value_2);
      s21_decimal r, q = s21_int128_binary_division(m1, m2, &r);
      s21_div_refine(&q, &r, m2, &power);
      s21_div_round(&q, r, m2);
      error = s21_div_fix_power(&q, &power, sign);
      if (error == 0 && power > 28) {
        error = sign ? 2 : 1;
      }
      if (error == 0) {
        *result = q;
        s21_set_power(result, power);
        s21_set_sign(result, sign);
      }
    }
  }
  return error;
}