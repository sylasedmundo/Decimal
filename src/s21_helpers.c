#include "s21_decimal.h"

int s21_decimal_get_sign(s21_decimal d) {
  return ((unsigned)d.bits[3] >> 31) & 1;
}

void s21_decimal_set_sign(s21_decimal *d, int sign) {
  if (d != NULL) {
    if (sign)
      d->bits[3] |= (1u << 31);
    else
      d->bits[3] &= ~(1u << 31);
  }
}

int s21_decimal_get_power(s21_decimal d) { return (d.bits[3] >> 16) & 0xFF; }

void s21_decimal_set_power(s21_decimal *d, int p) {
  if (d != NULL) {
    d->bits[3] &= 0xFF00FFFF;
    d->bits[3] |= ((p & 0xFF) << 16);
  }
}

int s21_decimal_get_empty1(s21_decimal d) { return (d.bits[3] >> 24) & 0x7F; }
int s21_decimal_get_empty2(s21_decimal d) { return d.bits[3] & 0xFFFF; }

int s21_is_correct_decimal(s21_decimal d) {
  int p = s21_decimal_get_power(d);
  return (p <= S21_DECIMAL_MAX_POWER && s21_decimal_get_empty1(d) == 0 &&
          s21_decimal_get_empty2(d) == 0);
}

int s21_decimal_even(s21_decimal v) { return (v.bits[0] & 1) == 0; }

s21_decimal s21_create_decimal_from_array(int d0, int d1, int d2, int d3) {
  s21_decimal r = {{d0, d1, d2, d3}};
  return r;
}

s21_decimal s21_create_decimal_from_data(int sign, int p, int d0, int d1,
                                         int d2) {
  s21_decimal r = {{d0, d1, d2, 0}};
  s21_decimal_set_power(&r, p);
  s21_decimal_set_sign(&r, sign);
  return r;
}

int s21_decimal_set_bits_from_string(int *bits, const char *str) {
  if (bits == NULL || str == NULL) return 1;
  *bits = 0;
  int len = strlen(str);
  for (int i = 0; i < len && i < 32; i++) {
    if (str[len - 1 - i] == '1') *bits |= (1 << i);
  }
  return 0;
}

s21_decimal s21_create_decimal_from_strings(const char *s0, const char *s1,
                                            const char *s2, const char *s3) {
  s21_decimal r = s21_decimal_get_zero();
  if (s0) s21_decimal_set_bits_from_string(&r.bits[0], s0);
  if (s1) s21_decimal_set_bits_from_string(&r.bits[1], s1);
  if (s2) s21_decimal_set_bits_from_string(&r.bits[2], s2);
  if (s3) s21_decimal_set_bits_from_string(&r.bits[3], s3);
  return r;
}

int s21_get_sign(s21_decimal v) { return s21_decimal_get_sign(v); }
void s21_set_sign(s21_decimal *v, int s) { s21_decimal_set_sign(v, s); }
int s21_get_power(s21_decimal v) { return s21_decimal_get_power(v); }
void s21_set_power(s21_decimal *v, int p) { s21_decimal_set_power(v, p); }

int s21_get_bit(s21_decimal v, int i) {
  return (v.bits[i / 32] >> (i % 32)) & 1;
}

void s21_set_bit_value(s21_decimal *v, int i, int b) {
  if (b)
    v->bits[i / 32] |= (1 << (i % 32));
  else
    v->bits[i / 32] &= ~(1 << (i % 32));
}

void s21_decimal_set_bit_value(s21_decimal *v, int i, int b) {
  s21_set_bit_value(v, i, b);
}

void s21_clear_decimal(s21_decimal *d) {
  d->bits[0] = d->bits[1] = d->bits[2] = d->bits[3] = 0;
}

s21_decimal s21_decimal_get_zero(void) {
  s21_decimal r;
  s21_clear_decimal(&r);
  return r;
}

s21_decimal s21_decimal_get_one(void) {
  s21_decimal r = s21_decimal_get_zero();
  r.bits[0] = 1;
  return r;
}

s21_decimal s21_decimal_get_ten(void) {
  s21_decimal r = s21_decimal_get_zero();
  r.bits[0] = 10;
  return r;
}

int s21_is_zero(s21_decimal v) {
  return v.bits[0] == 0 && v.bits[1] == 0 && v.bits[2] == 0;
}

s21_decimal s21_decimal_get_max(void) {
  s21_decimal r = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  return r;
}

s21_decimal s21_decimal_get_min(void) {
  s21_decimal r = s21_decimal_get_max();
  s21_set_sign(&r, 1);
  return r;
}

int s21_get_highest_bit(s21_decimal v) {
  int h = -1;
  for (int i = 95; i >= 0 && h == -1; i--) {
    if (s21_get_bit(v, i)) h = i;
  }
  return h;
}

s21_decimal s21_left_shift(s21_decimal v, int shift) {
  s21_decimal r = v;
  for (int s = 0; s < shift; s++) {
    int c0 = (r.bits[0] & 0x80000000) ? 1 : 0;
    int c1 = (r.bits[1] & 0x80000000) ? 1 : 0;
    r.bits[0] <<= 1;
    r.bits[1] = (r.bits[1] << 1) | c0;
    r.bits[2] = (r.bits[2] << 1) | c1;
  }
  return r;
}

s21_decimal s21_right_shift(s21_decimal v, int shift) {
  s21_decimal r = v;
  for (int s = 0; s < shift; s++) {
    int c2 = (r.bits[2] & 1) ? 1 : 0;
    int c1 = (r.bits[1] & 1) ? 1 : 0;
    r.bits[2] >>= 1;
    r.bits[1] = (r.bits[1] >> 1) | ((unsigned)c2 << 31);
    r.bits[0] = (r.bits[0] >> 1) | ((unsigned)c1 << 31);
  }
  return r;
}

s21_decimal s21_binary_add(s21_decimal d1, s21_decimal d2) {
  s21_decimal r = s21_decimal_get_zero();
  int carry = 0;
  for (int i = 0; i < 96; i++) {
    int sum = s21_get_bit(d1, i) + s21_get_bit(d2, i) + carry;
    s21_set_bit_value(&r, i, sum % 2);
    carry = sum / 2;
  }
  return r;
}

s21_decimal s21_binary_sub(s21_decimal d1, s21_decimal d2) {
  s21_decimal r = s21_decimal_get_zero();
  int borrow = 0;
  for (int i = 0; i < 96; i++) {
    int diff = s21_get_bit(d1, i) - s21_get_bit(d2, i) - borrow;
    if (diff < 0) {
      diff += 2;
      borrow = 1;
    } else {
      borrow = 0;
    }
    s21_set_bit_value(&r, i, diff);
  }
  return r;
}

s21_decimal s21_multiply_by_10(s21_decimal v) {
  return s21_binary_add(s21_left_shift(v, 3), s21_left_shift(v, 1));
}

s21_decimal s21_divide_by_10(s21_decimal v, s21_decimal *rem) {
  s21_decimal r = s21_decimal_get_zero();
  s21_decimal cur = s21_decimal_get_zero();
  for (int i = 95; i >= 0; i--) {
    cur = s21_left_shift(cur, 1);
    if (s21_get_bit(v, i)) cur.bits[0] |= 1;
    if (cur.bits[2] > 0 || cur.bits[1] > 0 || cur.bits[0] >= 10) {
      cur = s21_binary_sub(cur, s21_decimal_get_ten());
      s21_set_bit_value(&r, i, 1);
    }
  }
  if (rem != NULL) *rem = cur;
  return r;
}

static s21_int256 s21_int256_mul_10(s21_int256 v) {
  s21_int256 t8 = s21_int256_binary_shift_left(v, 3);
  s21_int256 t2 = s21_int256_binary_shift_left(v, 1);
  s21_int256 r;
  r.decimals[0] = s21_binary_add(t8.decimals[0], t2.decimals[0]);
  int c =
      (s21_int128_binary_compare(r.decimals[0], t8.decimals[0]) < 0) ? 1 : 0;
  r.decimals[1] = s21_binary_add(t8.decimals[1], t2.decimals[1]);
  if (c) r.decimals[1] = s21_binary_add(r.decimals[1], s21_decimal_get_one());
  return r;
}

void s21_leveling(s21_decimal v1, s21_decimal v2, s21_int256 *r1,
                  s21_int256 *r2) {
  int p1 = s21_decimal_get_power(v1), p2 = s21_decimal_get_power(v2);
  r1->decimals[0] = v1;
  r1->decimals[0].bits[3] = 0;
  r1->decimals[1] = s21_decimal_get_zero();
  r2->decimals[0] = v2;
  r2->decimals[0].bits[3] = 0;
  r2->decimals[1] = s21_decimal_get_zero();
  while (p1 < p2) {
    *r1 = s21_int256_mul_10(*r1);
    p1++;
  }
  while (p2 < p1) {
    *r2 = s21_int256_mul_10(*r2);
    p2++;
  }
}

s21_decimal s21_int128_binary_addition(s21_decimal d1, s21_decimal d2) {
  return s21_binary_add(d1, d2);
}

s21_decimal s21_int128_binary_multiplication(s21_decimal d1, s21_decimal d2) {
  s21_decimal r = s21_decimal_get_zero();
  for (int i = 0; i < 96; i++) {
    if (s21_get_bit(d2, i)) {
      r = s21_binary_add(r, s21_left_shift(d1, i));
    }
  }
  return r;
}

s21_decimal s21_int128_binary_division(s21_decimal d1, s21_decimal d2,
                                       s21_decimal *rem) {
  s21_decimal r = s21_decimal_get_zero();
  s21_decimal cur = s21_decimal_get_zero();
  for (int i = 95; i >= 0; i--) {
    cur = s21_left_shift(cur, 1);
    if (s21_get_bit(d1, i)) cur.bits[0] |= 1;
    if (s21_int128_binary_compare(cur, d2) >= 0) {
      cur = s21_binary_sub(cur, d2);
      s21_set_bit_value(&r, i, 1);
    }
  }
  if (rem != NULL) *rem = cur;
  return r;
}

int s21_can_multiply_by_10(s21_decimal v) {
  s21_decimal max = {{(int)0x99999999, (int)0x99999999, 0x19999999, 0}};
  return s21_int128_binary_compare(v, max) <= 0;
}

s21_decimal s21_bank_round_divide_by_10(s21_decimal v) {
  s21_decimal rem;
  s21_decimal q = s21_divide_by_10(v, &rem);
  int r = rem.bits[0];
  if (r > 5 || (r == 5 && (q.bits[0] & 1))) {
    q = s21_binary_add(q, s21_decimal_get_one());
  }
  return q;
}