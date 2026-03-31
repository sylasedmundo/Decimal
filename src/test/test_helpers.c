#include <check.h>

#include "../s21_decimal.h"

// Знак

START_TEST(test_get_sign_plus) {
  s21_decimal num;
  s21_clear_decimal(&num);
  num.bits[3] = 0;
  ck_assert_int_eq(s21_get_sign(num), 0);
}
END_TEST

START_TEST(test_get_sign_minus) {
  s21_decimal num;
  s21_clear_decimal(&num);
  num.bits[3] = 0x80000000;
  ck_assert_int_eq(s21_get_sign(num), 1);
}
END_TEST

START_TEST(test_set_sign_plus) {
  s21_decimal num;
  s21_clear_decimal(&num);
  s21_set_sign(&num, 0);
  ck_assert_int_eq(s21_get_sign(num), 0);
}
END_TEST

START_TEST(test_set_sign_minus) {
  s21_decimal num;
  s21_clear_decimal(&num);
  s21_set_sign(&num, 1);
  ck_assert_int_eq(s21_get_sign(num), 1);
}
END_TEST

START_TEST(test_set_sign_null) {
  s21_set_sign(NULL, 1);
  s21_decimal_set_sign(NULL, 0);
}
END_TEST

START_TEST(test_set_sign_preserves_power) {
  s21_decimal num;
  s21_clear_decimal(&num);
  s21_set_power(&num, 5);
  s21_set_sign(&num, 1);
  ck_assert_int_eq(s21_get_power(num), 5);
  ck_assert_int_eq(s21_get_sign(num), 1);
}
END_TEST

// Степень

START_TEST(test_get_power_zero) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(s21_get_power(num), 0);
}
END_TEST

START_TEST(test_set_get_power) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_power(&num, 10);
  ck_assert_int_eq(s21_get_power(num), 10);
}
END_TEST

START_TEST(test_set_power_max) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_power(&num, 28);
  ck_assert_int_eq(s21_get_power(num), 28);
}
END_TEST

START_TEST(test_set_power_null) {
  s21_set_power(NULL, 5);
  s21_decimal_set_power(NULL, 5);
}
END_TEST

START_TEST(test_set_power_preserves_sign) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_sign(&num, 1);
  s21_set_power(&num, 15);
  ck_assert_int_eq(s21_get_sign(num), 1);
  ck_assert_int_eq(s21_get_power(num), 15);
}
END_TEST

// Валидация

START_TEST(test_is_correct_valid) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_power(&num, 10);
  ck_assert_int_eq(s21_is_correct_decimal(num), 1);
}
END_TEST

START_TEST(test_is_correct_power_too_big) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_power(&num, 29);
  ck_assert_int_eq(s21_is_correct_decimal(num), 0);
}
END_TEST

START_TEST(test_is_correct_bad_empty1) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[3] = 0x01000000;
  ck_assert_int_eq(s21_is_correct_decimal(num), 0);
}
END_TEST

START_TEST(test_is_correct_bad_empty2) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[3] = 0x00000001;
  ck_assert_int_eq(s21_is_correct_decimal(num), 0);
}
END_TEST

START_TEST(test_get_empty1) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(s21_decimal_get_empty1(num), 0);
  num.bits[3] = 0x7F000000;
  ck_assert_int_eq(s21_decimal_get_empty1(num), 0x7F);
}
END_TEST

START_TEST(test_get_empty2) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(s21_decimal_get_empty2(num), 0);
  num.bits[3] = 0x0000FFFF;
  ck_assert_int_eq(s21_decimal_get_empty2(num), 0xFFFF);
}
END_TEST

// Чётность

START_TEST(test_even) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 4;
  ck_assert_int_eq(s21_decimal_even(num), 1);
}
END_TEST

START_TEST(test_odd) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 5;
  ck_assert_int_eq(s21_decimal_even(num), 0);
}
END_TEST

START_TEST(test_zero_is_even) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(s21_decimal_even(num), 1);
}
END_TEST

// Создание decimal

START_TEST(test_get_zero) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(num.bits[0], 0);
  ck_assert_int_eq(num.bits[1], 0);
  ck_assert_int_eq(num.bits[2], 0);
  ck_assert_int_eq(num.bits[3], 0);
}
END_TEST

START_TEST(test_get_one) {
  s21_decimal num = s21_decimal_get_one();
  ck_assert_int_eq(num.bits[0], 1);
  ck_assert_int_eq(num.bits[1], 0);
  ck_assert_int_eq(num.bits[2], 0);
  ck_assert_int_eq(num.bits[3], 0);
}
END_TEST

START_TEST(test_get_ten) {
  s21_decimal num = s21_decimal_get_ten();
  ck_assert_int_eq(num.bits[0], 10);
}
END_TEST

START_TEST(test_get_max) {
  s21_decimal num = s21_decimal_get_max();
  ck_assert_int_eq(num.bits[0], (int)0xFFFFFFFF);
  ck_assert_int_eq(num.bits[1], (int)0xFFFFFFFF);
  ck_assert_int_eq(num.bits[2], (int)0xFFFFFFFF);
  ck_assert_int_eq(s21_get_sign(num), 0);
}
END_TEST

START_TEST(test_get_min) {
  s21_decimal num = s21_decimal_get_min();
  ck_assert_int_eq(num.bits[0], (int)0xFFFFFFFF);
  ck_assert_int_eq(num.bits[1], (int)0xFFFFFFFF);
  ck_assert_int_eq(num.bits[2], (int)0xFFFFFFFF);
  ck_assert_int_eq(s21_get_sign(num), 1);
}
END_TEST

START_TEST(test_create_from_array) {
  s21_decimal num = s21_create_decimal_from_array(1, 2, 3, 4);
  ck_assert_int_eq(num.bits[0], 1);
  ck_assert_int_eq(num.bits[1], 2);
  ck_assert_int_eq(num.bits[2], 3);
  ck_assert_int_eq(num.bits[3], 4);
}
END_TEST

START_TEST(test_create_from_data) {
  s21_decimal num = s21_create_decimal_from_data(1, 5, 100, 200, 300);
  ck_assert_int_eq(num.bits[0], 100);
  ck_assert_int_eq(num.bits[1], 200);
  ck_assert_int_eq(num.bits[2], 300);
  ck_assert_int_eq(s21_get_sign(num), 1);
  ck_assert_int_eq(s21_get_power(num), 5);
}
END_TEST

START_TEST(test_create_from_strings) {
  s21_decimal num = s21_create_decimal_from_strings("101", "1", NULL, NULL);
  ck_assert_int_eq(num.bits[0], 5);
  ck_assert_int_eq(num.bits[1], 1);
  ck_assert_int_eq(num.bits[2], 0);
  ck_assert_int_eq(num.bits[3], 0);
}
END_TEST

START_TEST(test_set_bits_from_string_null) {
  int result = s21_decimal_set_bits_from_string(NULL, "101");
  ck_assert_int_eq(result, 1);

  int bits = 0;
  result = s21_decimal_set_bits_from_string(&bits, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

// Проверка нуля

START_TEST(test_is_zero) {
  s21_decimal zero = s21_decimal_get_zero();
  ck_assert_int_eq(s21_is_zero(zero), 1);
}
END_TEST

START_TEST(test_is_not_zero) {
  s21_decimal one = s21_decimal_get_one();
  ck_assert_int_eq(s21_is_zero(one), 0);
}
END_TEST

START_TEST(test_is_not_zero_bits1) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[1] = 1;
  ck_assert_int_eq(s21_is_zero(num), 0);
}
END_TEST

START_TEST(test_is_not_zero_bits2) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[2] = 1;
  ck_assert_int_eq(s21_is_zero(num), 0);
}
END_TEST

// Битовые операции

START_TEST(test_get_bit) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 5;
  ck_assert_int_eq(s21_get_bit(num, 0), 1);
  ck_assert_int_eq(s21_get_bit(num, 1), 0);
  ck_assert_int_eq(s21_get_bit(num, 2), 1);
}
END_TEST

START_TEST(test_set_bit_value) {
  s21_decimal num = s21_decimal_get_zero();
  s21_set_bit_value(&num, 0, 1);
  ck_assert_int_eq(num.bits[0], 1);

  s21_set_bit_value(&num, 5, 1);
  ck_assert_int_eq(num.bits[0], 33);

  s21_set_bit_value(&num, 0, 0);
  ck_assert_int_eq(num.bits[0], 32);
}
END_TEST

START_TEST(test_decimal_set_bit_value_alias) {
  s21_decimal num = s21_decimal_get_zero();
  s21_decimal_set_bit_value(&num, 3, 1);
  ck_assert_int_eq(num.bits[0], 8);

  s21_decimal_set_bit_value(&num, 3, 0);
  ck_assert_int_eq(num.bits[0], 0);
}
END_TEST

START_TEST(test_get_highest_bit) {
  s21_decimal num = s21_decimal_get_zero();
  ck_assert_int_eq(s21_get_highest_bit(num), -1);

  num.bits[0] = 8;
  ck_assert_int_eq(s21_get_highest_bit(num), 3);

  num.bits[0] = 0;
  num.bits[2] = 1;
  ck_assert_int_eq(s21_get_highest_bit(num), 64);
}
END_TEST

// Сдвиги

START_TEST(test_left_shift) {
  s21_decimal num = s21_decimal_get_one();
  s21_decimal result = s21_left_shift(num, 2);
  ck_assert_int_eq(result.bits[0], 4);
}
END_TEST

START_TEST(test_left_shift_carry) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = (int)0x80000000;
  s21_decimal result = s21_left_shift(num, 1);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 1);
}
END_TEST

START_TEST(test_right_shift) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 8;
  s21_decimal result = s21_right_shift(num, 2);
  ck_assert_int_eq(result.bits[0], 2);
}
END_TEST

START_TEST(test_right_shift_carry) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[1] = 1;
  s21_decimal result = s21_right_shift(num, 1);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[0], (int)0x80000000);
}
END_TEST

// Арифметика мантисс

START_TEST(test_binary_add) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 100;
  b.bits[0] = 200;
  s21_decimal res = s21_binary_add(a, b);
  ck_assert_int_eq(res.bits[0], 300);
}
END_TEST

START_TEST(test_binary_add_carry) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = (int)0xFFFFFFFF;
  b.bits[0] = 1;
  s21_decimal res = s21_binary_add(a, b);
  ck_assert_int_eq(res.bits[0], 0);
  ck_assert_int_eq(res.bits[1], 1);
}
END_TEST

START_TEST(test_binary_sub) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 300;
  b.bits[0] = 100;
  s21_decimal res = s21_binary_sub(a, b);
  ck_assert_int_eq(res.bits[0], 200);
}
END_TEST

START_TEST(test_binary_sub_borrow) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 0;
  a.bits[1] = 1;
  b.bits[0] = 1;
  s21_decimal res = s21_binary_sub(a, b);
  ck_assert_int_eq(res.bits[0], (int)0xFFFFFFFF);
  ck_assert_int_eq(res.bits[1], 0);
}
END_TEST

START_TEST(test_multiply_by_10) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 5;
  s21_decimal res = s21_multiply_by_10(num);
  ck_assert_int_eq(res.bits[0], 50);
}
END_TEST

START_TEST(test_divide_by_10) {
  s21_decimal num = s21_decimal_get_zero();
  s21_decimal remainder;
  num.bits[0] = 57;
  s21_decimal res = s21_divide_by_10(num, &remainder);
  ck_assert_int_eq(res.bits[0], 5);
  ck_assert_int_eq(remainder.bits[0], 7);
}
END_TEST

START_TEST(test_divide_by_10_null_remainder) {
  s21_decimal num = s21_decimal_get_zero();
  num.bits[0] = 100;
  s21_decimal res = s21_divide_by_10(num, NULL);
  ck_assert_int_eq(res.bits[0], 10);
}
END_TEST

// Совместимость

START_TEST(test_int128_binary_addition) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 50;
  b.bits[0] = 25;
  s21_decimal res = s21_int128_binary_addition(a, b);
  ck_assert_int_eq(res.bits[0], 75);
}
END_TEST

START_TEST(test_int128_binary_multiplication) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 7;
  b.bits[0] = 6;
  s21_decimal res = s21_int128_binary_multiplication(a, b);
  ck_assert_int_eq(res.bits[0], 42);
}
END_TEST

START_TEST(test_int128_binary_multiplication_zero) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 12345;
  s21_decimal res = s21_int128_binary_multiplication(a, b);
  ck_assert_int_eq(res.bits[0], 0);
}
END_TEST

START_TEST(test_int128_binary_division) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  s21_decimal rem;
  a.bits[0] = 43;
  b.bits[0] = 7;
  s21_decimal res = s21_int128_binary_division(a, b, &rem);
  ck_assert_int_eq(res.bits[0], 6);
  ck_assert_int_eq(rem.bits[0], 1);
}
END_TEST

START_TEST(test_int128_binary_division_exact) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  s21_decimal rem;
  a.bits[0] = 42;
  b.bits[0] = 6;
  s21_decimal res = s21_int128_binary_division(a, b, &rem);
  ck_assert_int_eq(res.bits[0], 7);
  ck_assert_int_eq(rem.bits[0], 0);
}
END_TEST

// Leveling

START_TEST(test_leveling_same_power) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 5;
  b.bits[0] = 3;
  s21_set_power(&a, 2);
  s21_set_power(&b, 2);

  s21_int256 r1, r2;
  s21_leveling(a, b, &r1, &r2);
  ck_assert_int_eq(r1.decimals[0].bits[0], 5);
  ck_assert_int_eq(r2.decimals[0].bits[0], 3);
}
END_TEST

START_TEST(test_leveling_different_power) {
  s21_decimal a = s21_decimal_get_zero();
  s21_decimal b = s21_decimal_get_zero();
  a.bits[0] = 5;
  b.bits[0] = 3;
  s21_set_power(&a, 1);
  s21_set_power(&b, 3);

  s21_int256 r1, r2;
  s21_leveling(a, b, &r1, &r2);
  ck_assert_int_eq(r1.decimals[0].bits[0], 500);
  ck_assert_int_eq(r2.decimals[0].bits[0], 3);
}
END_TEST

Suite *helpers_suite(void) {
  Suite *s = suite_create("Helpers");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_get_sign_plus);
  tcase_add_test(tc, test_get_sign_minus);
  tcase_add_test(tc, test_set_sign_plus);
  tcase_add_test(tc, test_set_sign_minus);
  tcase_add_test(tc, test_set_sign_null);
  tcase_add_test(tc, test_set_sign_preserves_power);
  tcase_add_test(tc, test_get_power_zero);
  tcase_add_test(tc, test_set_get_power);
  tcase_add_test(tc, test_set_power_max);
  tcase_add_test(tc, test_set_power_null);
  tcase_add_test(tc, test_set_power_preserves_sign);
  tcase_add_test(tc, test_is_correct_valid);
  tcase_add_test(tc, test_is_correct_power_too_big);
  tcase_add_test(tc, test_is_correct_bad_empty1);
  tcase_add_test(tc, test_is_correct_bad_empty2);
  tcase_add_test(tc, test_get_empty1);
  tcase_add_test(tc, test_get_empty2);
  tcase_add_test(tc, test_even);
  tcase_add_test(tc, test_odd);
  tcase_add_test(tc, test_zero_is_even);
  tcase_add_test(tc, test_get_zero);
  tcase_add_test(tc, test_get_one);
  tcase_add_test(tc, test_get_ten);
  tcase_add_test(tc, test_get_max);
  tcase_add_test(tc, test_get_min);
  tcase_add_test(tc, test_create_from_array);
  tcase_add_test(tc, test_create_from_data);
  tcase_add_test(tc, test_create_from_strings);
  tcase_add_test(tc, test_set_bits_from_string_null);
  tcase_add_test(tc, test_is_zero);
  tcase_add_test(tc, test_is_not_zero);
  tcase_add_test(tc, test_is_not_zero_bits1);
  tcase_add_test(tc, test_is_not_zero_bits2);
  tcase_add_test(tc, test_get_bit);
  tcase_add_test(tc, test_set_bit_value);
  tcase_add_test(tc, test_decimal_set_bit_value_alias);
  tcase_add_test(tc, test_get_highest_bit);
  tcase_add_test(tc, test_left_shift);
  tcase_add_test(tc, test_left_shift_carry);
  tcase_add_test(tc, test_right_shift);
  tcase_add_test(tc, test_right_shift_carry);
  tcase_add_test(tc, test_binary_add);
  tcase_add_test(tc, test_binary_add_carry);
  tcase_add_test(tc, test_binary_sub);
  tcase_add_test(tc, test_binary_sub_borrow);
  tcase_add_test(tc, test_multiply_by_10);
  tcase_add_test(tc, test_divide_by_10);
  tcase_add_test(tc, test_divide_by_10_null_remainder);
  tcase_add_test(tc, test_int128_binary_addition);
  tcase_add_test(tc, test_int128_binary_multiplication);
  tcase_add_test(tc, test_int128_binary_multiplication_zero);
  tcase_add_test(tc, test_int128_binary_division);
  tcase_add_test(tc, test_int128_binary_division_exact);
  tcase_add_test(tc, test_leveling_same_power);
  tcase_add_test(tc, test_leveling_different_power);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = helpers_suite();
  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);

  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}
