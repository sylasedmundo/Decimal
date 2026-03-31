#include <check.h>

#include "../s21_decimal.h"

// Базовые битовые операции для int

START_TEST(test_is_set_bit_basic) {
  ck_assert_int_eq(s21_is_set_bit(5, 0), 1);
  ck_assert_int_eq(s21_is_set_bit(5, 1), 0);
  ck_assert_int_eq(s21_is_set_bit(5, 2), 1);
  ck_assert_int_eq(s21_is_set_bit(8, 3), 1);
}
END_TEST

START_TEST(test_is_set_bit_edges) {
  ck_assert_int_eq(s21_is_set_bit(0, 0), 0);
  ck_assert_int_eq(s21_is_set_bit(0, 31), 0);
  ck_assert_int_eq(s21_is_set_bit(-1, 31), 1);
  ck_assert_int_eq(s21_is_set_bit(-1, 0), 1);
  ck_assert_int_eq(s21_is_set_bit(1 << 15, 15), 1);
  ck_assert_int_eq(s21_is_set_bit(1 << 15, 14), 0);
}
END_TEST

START_TEST(test_set_bit_basic) {
  ck_assert_int_eq(s21_set_bit(0, 0), 1);
  ck_assert_int_eq(s21_set_bit(0, 3), 8);
  ck_assert_int_eq(s21_set_bit(1, 1), 3);
}
END_TEST

START_TEST(test_set_bit_already_set) {
  ck_assert_int_eq(s21_set_bit(5, 0), 5);
  ck_assert_int_eq(s21_set_bit(5, 2), 5);
  ck_assert_int_eq(s21_set_bit(0xFF, 7), 0xFF);
}
END_TEST

START_TEST(test_reset_bit_basic) {
  ck_assert_int_eq(s21_reset_bit(7, 1), 5);
  ck_assert_int_eq(s21_reset_bit(8, 3), 0);
  ck_assert_int_eq(s21_reset_bit(15, 0), 14);
}
END_TEST

START_TEST(test_reset_bit_already_zero) {
  ck_assert_int_eq(s21_reset_bit(0, 0), 0);
  ck_assert_int_eq(s21_reset_bit(4, 0), 4);
  ck_assert_int_eq(s21_reset_bit(8, 0), 8);
}
END_TEST

// Битовые операции для decimal

START_TEST(test_decimal_is_set_bit) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 5;

  ck_assert_int_eq(s21_decimal_is_set_bit(d, 0), 1);
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 1), 0);
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 2), 1);

  d.bits[1] = 1;
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 32), 1);
}
END_TEST

START_TEST(test_decimal_is_set_bit_high) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[2] = 1;
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 64), 1);
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 65), 0);

  d.bits[2] = 0x80000000;
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 95), 1);
  ck_assert_int_eq(s21_decimal_is_set_bit(d, 94), 0);
}
END_TEST

START_TEST(test_decimal_set_bit) {
  s21_decimal d = s21_decimal_get_zero();

  d = s21_decimal_set_bit(d, 0);
  ck_assert_int_eq(d.bits[0], 1);

  d = s21_decimal_set_bit(d, 5);
  ck_assert_int_eq(d.bits[0], 33);

  d = s21_decimal_set_bit(d, 32);
  ck_assert_int_eq(d.bits[1], 1);
}
END_TEST

START_TEST(test_decimal_set_bit_high) {
  s21_decimal d = s21_decimal_get_zero();

  d = s21_decimal_set_bit(d, 64);
  ck_assert_int_eq(d.bits[2], 1);

  d = s21_decimal_set_bit(d, 95);
  ck_assert_int_eq(d.bits[2], (int)0x80000001);
}
END_TEST

START_TEST(test_get_not_zero_bit) {
  s21_decimal d = s21_decimal_get_zero();
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), -1);

  d.bits[0] = 8;
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), 3);

  d.bits[0] = 0;
  d.bits[1] = 1;
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), 32);
}
END_TEST

START_TEST(test_get_not_zero_bit_high) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[2] = 0x80000000;
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), 95);

  d = s21_decimal_get_zero();
  d.bits[2] = 1;
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), 64);

  d.bits[0] = 1;
  ck_assert_int_eq(s21_decimal_get_not_zero_bit(d), 64);
}
END_TEST

// Проверка равенства нулю и сравнение

START_TEST(test_binary_equal_zero) {
  s21_decimal d = s21_decimal_get_zero();
  ck_assert_int_eq(s21_int128_binary_equal_zero(d), 1);

  d.bits[0] = 1;
  ck_assert_int_eq(s21_int128_binary_equal_zero(d), 0);
}
END_TEST

START_TEST(test_binary_equal_zero_each_word) {
  s21_decimal d = s21_decimal_get_zero();

  d.bits[1] = 1;
  ck_assert_int_eq(s21_int128_binary_equal_zero(d), 0);

  d.bits[1] = 0;
  d.bits[2] = 1;
  ck_assert_int_eq(s21_int128_binary_equal_zero(d), 0);

  d.bits[2] = 0;
  d.bits[3] = 1;
  ck_assert_int_eq(s21_int128_binary_equal_zero(d), 1);
}
END_TEST

START_TEST(test_binary_compare) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[0] = 100;
  d2.bits[0] = 200;

  ck_assert_int_lt(s21_int128_binary_compare(d1, d2), 0);
  ck_assert_int_gt(s21_int128_binary_compare(d2, d1), 0);

  d2.bits[0] = 100;
  ck_assert_int_eq(s21_int128_binary_compare(d1, d2), 0);
}
END_TEST

START_TEST(test_binary_compare_high_words) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[2] = 1;
  d2.bits[2] = 2;
  ck_assert_int_lt(s21_int128_binary_compare(d1, d2), 0);

  d1.bits[2] = 2;
  d2.bits[2] = 1;
  ck_assert_int_gt(s21_int128_binary_compare(d1, d2), 0);

  d1.bits[1] = 5;
  d1.bits[2] = 1;
  d2.bits[1] = 3;
  d2.bits[2] = 1;
  ck_assert_int_gt(s21_int128_binary_compare(d1, d2), 0);
}
END_TEST

START_TEST(test_int256_compare) {
  s21_int256 a, b;
  a.decimals[0] = s21_decimal_get_zero();
  a.decimals[1] = s21_decimal_get_zero();
  b.decimals[0] = s21_decimal_get_zero();
  b.decimals[1] = s21_decimal_get_zero();

  ck_assert_int_eq(s21_int256_binary_compare(a, b), 0);

  a.decimals[0].bits[0] = 5;
  ck_assert_int_gt(s21_int256_binary_compare(a, b), 0);
  ck_assert_int_lt(s21_int256_binary_compare(b, a), 0);

  b.decimals[0].bits[0] = 5;
  ck_assert_int_eq(s21_int256_binary_compare(a, b), 0);

  a.decimals[1].bits[0] = 1;
  ck_assert_int_gt(s21_int256_binary_compare(a, b), 0);

  b.decimals[1].bits[0] = 2;
  ck_assert_int_lt(s21_int256_binary_compare(a, b), 0);
}
END_TEST

// Логические операции

START_TEST(test_binary_and) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[0] = 0b1010;
  d2.bits[0] = 0b1100;

  s21_decimal res = s21_int128_binary_and(d1, d2);
  ck_assert_int_eq(res.bits[0], 0b1000);
}
END_TEST

START_TEST(test_binary_and_all_words) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[0] = 0xFF;
  d1.bits[1] = 0xF0;
  d1.bits[2] = 0x0F;
  d2.bits[0] = 0x0F;
  d2.bits[1] = 0xFF;
  d2.bits[2] = 0xFF;

  s21_decimal res = s21_int128_binary_and(d1, d2);
  ck_assert_int_eq(res.bits[0], 0x0F);
  ck_assert_int_eq(res.bits[1], 0xF0);
  ck_assert_int_eq(res.bits[2], 0x0F);
  ck_assert_int_eq(res.bits[3], 0);
}
END_TEST

START_TEST(test_binary_xor) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[0] = 0b1010;
  d2.bits[0] = 0b1100;

  s21_decimal res = s21_int128_binary_xor(d1, d2);
  ck_assert_int_eq(res.bits[0], 0b0110);
}
END_TEST

START_TEST(test_binary_xor_all_words) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();

  d1.bits[0] = 0xFF;
  d1.bits[1] = 0xFF;
  d1.bits[2] = 0xFF;
  d2.bits[0] = 0xFF;
  d2.bits[1] = 0xFF;
  d2.bits[2] = 0xFF;

  s21_decimal res = s21_int128_binary_xor(d1, d2);
  ck_assert_int_eq(res.bits[0], 0);
  ck_assert_int_eq(res.bits[1], 0);
  ck_assert_int_eq(res.bits[2], 0);
}
END_TEST

START_TEST(test_binary_not) {
  s21_decimal d = s21_decimal_get_zero();
  s21_decimal res = s21_int128_binary_not(d);

  ck_assert_int_eq(res.bits[0], ~0);
  ck_assert_int_eq(res.bits[1], ~0);
  ck_assert_int_eq(res.bits[2], ~0);
}
END_TEST

START_TEST(test_binary_not_nonzero) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 0xFF00FF00;
  d.bits[1] = 0x12345678;

  s21_decimal res = s21_int128_binary_not(d);
  ck_assert_int_eq(res.bits[0], (int)0x00FF00FF);
  ck_assert_int_eq(res.bits[1], (int)~0x12345678);
  ck_assert_int_eq(res.bits[3], 0);
}
END_TEST

// Сдвиги для decimal

START_TEST(test_shift_left_one) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 1;

  d = s21_int128_binary_shift_left_one(d);
  ck_assert_int_eq(d.bits[0], 2);

  d = s21_int128_binary_shift_left_one(d);
  ck_assert_int_eq(d.bits[0], 4);
}
END_TEST

START_TEST(test_shift_left_one_carry) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = (int)0x80000000;

  d = s21_int128_binary_shift_left_one(d);
  ck_assert_int_eq(d.bits[0], 0);
  ck_assert_int_eq(d.bits[1], 1);

  d = s21_decimal_get_zero();
  d.bits[1] = (int)0x80000000;

  d = s21_int128_binary_shift_left_one(d);
  ck_assert_int_eq(d.bits[1], 0);
  ck_assert_int_eq(d.bits[2], 1);
}
END_TEST

START_TEST(test_shift_right_one) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 4;

  d = s21_int128_binary_shift_right_one(d);
  ck_assert_int_eq(d.bits[0], 2);

  d = s21_int128_binary_shift_right_one(d);
  ck_assert_int_eq(d.bits[0], 1);
}
END_TEST

START_TEST(test_shift_right_one_carry) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[1] = 1;

  d = s21_int128_binary_shift_right_one(d);
  ck_assert_int_eq(d.bits[1], 0);
  ck_assert_int_eq(d.bits[0], (int)0x80000000);

  d = s21_decimal_get_zero();
  d.bits[2] = 1;
  d = s21_int128_binary_shift_right_one(d);
  ck_assert_int_eq(d.bits[2], 0);
  ck_assert_int_eq(d.bits[1], (int)0x80000000);
}
END_TEST

START_TEST(test_shift_left) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 1;

  d = s21_int128_binary_shift_left(d, 5);
  ck_assert_int_eq(d.bits[0], 32);
}
END_TEST

START_TEST(test_shift_left_large) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 1;

  d = s21_int128_binary_shift_left(d, 32);
  ck_assert_int_eq(d.bits[0], 0);
  ck_assert_int_eq(d.bits[1], 1);

  d = s21_int128_binary_shift_left(d, 32);
  ck_assert_int_eq(d.bits[1], 0);
  ck_assert_int_eq(d.bits[2], 1);

  d = s21_decimal_get_zero();
  d.bits[0] = 1;
  d = s21_int128_binary_shift_left(d, 35);
  ck_assert_int_eq(d.bits[0], 0);
  ck_assert_int_eq(d.bits[1], 8);
}
END_TEST

START_TEST(test_shift_right) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[0] = 64;

  d = s21_int128_binary_shift_right(d, 3);
  ck_assert_int_eq(d.bits[0], 8);
}
END_TEST

START_TEST(test_shift_right_large) {
  s21_decimal d = s21_decimal_get_zero();
  d.bits[2] = 1;

  d = s21_int128_binary_shift_right(d, 32);
  ck_assert_int_eq(d.bits[2], 0);
  ck_assert_int_eq(d.bits[1], 1);

  d = s21_int128_binary_shift_right(d, 32);
  ck_assert_int_eq(d.bits[1], 0);
  ck_assert_int_eq(d.bits[0], 1);

  d = s21_decimal_get_zero();
  d.bits[2] = 8;
  d = s21_int128_binary_shift_right(d, 35);
  ck_assert_int_eq(d.bits[2], 0);
  ck_assert_int_eq(d.bits[1], 1);
}
END_TEST

// Сдвиги для int256

START_TEST(test_int256_shift_left) {
  s21_int256 v;
  v.decimals[0] = s21_decimal_get_zero();
  v.decimals[1] = s21_decimal_get_zero();
  v.decimals[0].bits[0] = 1;

  v = s21_int256_binary_shift_left(v, 1);
  ck_assert_int_eq(v.decimals[0].bits[0], 2);

  v = s21_int256_binary_shift_left(v, 3);
  ck_assert_int_eq(v.decimals[0].bits[0], 16);
}
END_TEST

START_TEST(test_int256_shift_left_carry) {
  s21_int256 v;
  v.decimals[0] = s21_decimal_get_zero();
  v.decimals[1] = s21_decimal_get_zero();
  v.decimals[0].bits[2] = (int)0x80000000;

  v = s21_int256_binary_shift_left(v, 1);
  ck_assert_int_eq(v.decimals[0].bits[2], 0);
  ck_assert_int_eq(v.decimals[1].bits[0], 1);
}
END_TEST

START_TEST(test_int256_shift_right) {
  s21_int256 v;
  v.decimals[0] = s21_decimal_get_zero();
  v.decimals[1] = s21_decimal_get_zero();
  v.decimals[0].bits[0] = 8;

  v = s21_int256_binary_shift_right(v, 1);
  ck_assert_int_eq(v.decimals[0].bits[0], 4);

  v = s21_int256_binary_shift_right(v, 2);
  ck_assert_int_eq(v.decimals[0].bits[0], 1);
}
END_TEST

START_TEST(test_int256_shift_right_carry) {
  s21_int256 v;
  v.decimals[0] = s21_decimal_get_zero();
  v.decimals[1] = s21_decimal_get_zero();
  v.decimals[1].bits[0] = 1;

  v = s21_int256_binary_shift_right(v, 1);
  ck_assert_int_eq(v.decimals[1].bits[0], 0);
  ck_assert_int_eq(v.decimals[0].bits[2], (int)0x80000000);
}
END_TEST

Suite *binary_suite(void) {
  Suite *s = suite_create("Binary");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_is_set_bit_basic);
  tcase_add_test(tc, test_is_set_bit_edges);
  tcase_add_test(tc, test_set_bit_basic);
  tcase_add_test(tc, test_set_bit_already_set);
  tcase_add_test(tc, test_reset_bit_basic);
  tcase_add_test(tc, test_reset_bit_already_zero);
  tcase_add_test(tc, test_decimal_is_set_bit);
  tcase_add_test(tc, test_decimal_is_set_bit_high);
  tcase_add_test(tc, test_decimal_set_bit);
  tcase_add_test(tc, test_decimal_set_bit_high);
  tcase_add_test(tc, test_get_not_zero_bit);
  tcase_add_test(tc, test_get_not_zero_bit_high);
  tcase_add_test(tc, test_binary_equal_zero);
  tcase_add_test(tc, test_binary_equal_zero_each_word);
  tcase_add_test(tc, test_binary_compare);
  tcase_add_test(tc, test_binary_compare_high_words);
  tcase_add_test(tc, test_int256_compare);
  tcase_add_test(tc, test_binary_and);
  tcase_add_test(tc, test_binary_and_all_words);
  tcase_add_test(tc, test_binary_xor);
  tcase_add_test(tc, test_binary_xor_all_words);
  tcase_add_test(tc, test_binary_not);
  tcase_add_test(tc, test_binary_not_nonzero);
  tcase_add_test(tc, test_shift_left_one);
  tcase_add_test(tc, test_shift_left_one_carry);
  tcase_add_test(tc, test_shift_right_one);
  tcase_add_test(tc, test_shift_right_one_carry);
  tcase_add_test(tc, test_shift_left);
  tcase_add_test(tc, test_shift_left_large);
  tcase_add_test(tc, test_shift_right);
  tcase_add_test(tc, test_shift_right_large);
  tcase_add_test(tc, test_int256_shift_left);
  tcase_add_test(tc, test_int256_shift_left_carry);
  tcase_add_test(tc, test_int256_shift_right);
  tcase_add_test(tc, test_int256_shift_right_carry);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = binary_suite();
  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);

  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}