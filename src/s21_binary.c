#include "s21_decimal.h"

int s21_is_set_bit(int number, int index) { return (number >> index) & 1; }

int s21_set_bit(int number, int index) { return number | (1 << index); }

int s21_reset_bit(int number, int index) { return number & ~(1 << index); }

int s21_decimal_is_set_bit(s21_decimal decimal, int index) {
  return s21_is_set_bit(decimal.bits[index / 32], index % 32);
}

s21_decimal s21_decimal_set_bit(s21_decimal decimal, int index) {
  decimal.bits[index / 32] = s21_set_bit(decimal.bits[index / 32], index % 32);
  return decimal;
}

int s21_decimal_get_not_zero_bit(s21_decimal decimal) {
  int result = -1;
  for (int i = 95; i >= 0 && result == -1; i--) {
    if (s21_decimal_is_set_bit(decimal, i)) {
      result = i;
    }
  }
  return result;
}

int s21_int128_binary_equal_zero(s21_decimal d) {
  return (d.bits[0] == 0) && (d.bits[1] == 0) && (d.bits[2] == 0);
}

int s21_int128_binary_compare(s21_decimal d1, s21_decimal d2) {
  int result = 0;
  for (int i = 2; i >= 0 && result == 0; i--) {
    unsigned u1 = (unsigned)d1.bits[i], u2 = (unsigned)d2.bits[i];
    if (u1 < u2)
      result = -1;
    else if (u1 > u2)
      result = 1;
  }
  return result;
}

int s21_int256_binary_compare(s21_int256 d1, s21_int256 d2) {
  int result = s21_int128_binary_compare(d1.decimals[1], d2.decimals[1]);
  if (result == 0) {
    result = s21_int128_binary_compare(d1.decimals[0], d2.decimals[0]);
  }
  return result;
}

s21_decimal s21_int128_binary_and(s21_decimal d1, s21_decimal d2) {
  s21_decimal r = {{d1.bits[0] & d2.bits[0], d1.bits[1] & d2.bits[1],
                    d1.bits[2] & d2.bits[2], 0}};
  return r;
}

s21_decimal s21_int128_binary_xor(s21_decimal d1, s21_decimal d2) {
  s21_decimal r = {{d1.bits[0] ^ d2.bits[0], d1.bits[1] ^ d2.bits[1],
                    d1.bits[2] ^ d2.bits[2], 0}};
  return r;
}

s21_decimal s21_int128_binary_not(s21_decimal d) {
  s21_decimal r = {{~d.bits[0], ~d.bits[1], ~d.bits[2], 0}};
  return r;
}

s21_decimal s21_int128_binary_shift_left_one(s21_decimal d) {
  s21_decimal r;
  int c0 = ((unsigned)d.bits[0] >> 31) & 1;
  int c1 = ((unsigned)d.bits[1] >> 31) & 1;
  r.bits[0] = d.bits[0] << 1;
  r.bits[1] = (d.bits[1] << 1) | c0;
  r.bits[2] = (d.bits[2] << 1) | c1;
  r.bits[3] = 0;
  return r;
}

s21_decimal s21_int128_binary_shift_right_one(s21_decimal d) {
  s21_decimal r;
  int c2 = ((unsigned)(d.bits[2] & 1)) << 31;
  int c1 = ((unsigned)(d.bits[1] & 1)) << 31;
  r.bits[2] = (int)((unsigned)d.bits[2] >> 1);
  r.bits[1] = ((int)((unsigned)d.bits[1] >> 1)) | c2;
  r.bits[0] = ((int)((unsigned)d.bits[0] >> 1)) | c1;
  r.bits[3] = 0;
  return r;
}

s21_decimal s21_int128_binary_shift_left(s21_decimal d, int shift) {
  s21_decimal r = d;
  while (shift >= 32) {
    r.bits[2] = r.bits[1];
    r.bits[1] = r.bits[0];
    r.bits[0] = 0;
    shift -= 32;
  }
  for (int i = 0; i < shift; i++) {
    r = s21_int128_binary_shift_left_one(r);
  }
  return r;
}

s21_decimal s21_int128_binary_shift_right(s21_decimal d, int shift) {
  s21_decimal r = d;
  while (shift >= 32) {
    r.bits[0] = r.bits[1];
    r.bits[1] = r.bits[2];
    r.bits[2] = 0;
    shift -= 32;
  }
  for (int i = 0; i < shift; i++) {
    r = s21_int128_binary_shift_right_one(r);
  }
  return r;
}

s21_int256 s21_int256_binary_shift_left(s21_int256 d, int shift) {
  s21_int256 r = d;
  for (int i = 0; i < shift; i++) {
    int carry = s21_decimal_is_set_bit(r.decimals[0], 95);
    r.decimals[0] = s21_int128_binary_shift_left_one(r.decimals[0]);
    r.decimals[1] = s21_int128_binary_shift_left_one(r.decimals[1]);
    if (carry) {
      r.decimals[1] = s21_decimal_set_bit(r.decimals[1], 0);
    }
  }
  return r;
}

s21_int256 s21_int256_binary_shift_right(s21_int256 d, int shift) {
  s21_int256 r = d;
  for (int i = 0; i < shift; i++) {
    int carry = s21_decimal_is_set_bit(r.decimals[1], 0);
    r.decimals[0] = s21_int128_binary_shift_right_one(r.decimals[0]);
    r.decimals[1] = s21_int128_binary_shift_right_one(r.decimals[1]);
    if (carry) {
      r.decimals[0] = s21_decimal_set_bit(r.decimals[0], 95);
    }
  }
  return r;
}