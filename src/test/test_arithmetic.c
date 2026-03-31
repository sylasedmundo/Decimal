#include <check.h>

#include "../s21_decimal.h"

// СЛОЖЕНИЕ

START_TEST(test_add_simple) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(5, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 8);
}
END_TEST

START_TEST(test_add_negative) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-5, &d1);
  s21_from_int_to_decimal(-3, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -8);
}
END_TEST

START_TEST(test_add_mixed_signs) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(10, &d1);
  s21_from_int_to_decimal(-3, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 7);
}
END_TEST

START_TEST(test_add_mixed_signs2) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-10, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -7);
}
END_TEST

START_TEST(test_add_cancel_to_zero) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(5, &d1);
  s21_from_int_to_decimal(-5, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 0);
}
END_TEST

START_TEST(test_add_zero) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(42, &d1);
  s21_from_int_to_decimal(0, &d2);
  int code = s21_add(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 42);
}
END_TEST

// Разные степени

START_TEST(test_add_different_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 15;
  s21_set_power(&d1, 1);

  s21_decimal d2 = s21_decimal_get_zero();
  d2.bits[0] = 23;
  s21_set_power(&d2, 1);

  s21_decimal result;
  int code = s21_add(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 3.8f, 0.01f);
}
END_TEST

START_TEST(test_add_different_power2) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 15;
  s21_set_power(&d1, 1);

  s21_decimal d2;
  s21_from_int_to_decimal(2, &d2);

  s21_decimal result;
  int code = s21_add(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 3.5f, 0.01f);
}
END_TEST

START_TEST(test_add_null_result) {
  s21_decimal d1, d2;
  s21_from_int_to_decimal(1, &d1);
  s21_from_int_to_decimal(2, &d2);
  int code = s21_add(d1, d2, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

// СЛОЖЕНИЕ

START_TEST(test_add_overflow_positive) {
  s21_decimal max = s21_decimal_get_max();
  s21_decimal one = s21_decimal_get_one();
  s21_decimal result;
  int code = s21_add(max, one, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_add_overflow_negative) {
  s21_decimal min = s21_decimal_get_max();
  s21_set_sign(&min, 1);
  s21_decimal one = s21_decimal_get_one();
  s21_set_sign(&one, 1);
  s21_decimal result;
  int code = s21_add(min, one, &result);
  ck_assert_int_eq(code, 2);
}
END_TEST

// ВЫЧИТАНИЕ

START_TEST(test_sub_simple) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(10, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_sub(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 7);
}
END_TEST

START_TEST(test_sub_negative_result) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(3, &d1);
  s21_from_int_to_decimal(10, &d2);
  int code = s21_sub(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -7);
}
END_TEST

START_TEST(test_sub_both_negative) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-5, &d1);
  s21_from_int_to_decimal(-3, &d2);
  int code = s21_sub(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -2);
}
END_TEST

START_TEST(test_sub_with_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 11;
  s21_set_power(&d1, 1);

  s21_decimal d2 = s21_decimal_get_zero();
  d2.bits[0] = 1;
  s21_set_power(&d2, 1);

  s21_decimal result;
  int code = s21_sub(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 1.0f, 0.01f);
}
END_TEST

// УМНОЖЕНИЕ

START_TEST(test_mul_simple) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(5, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_mul(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 15);
}
END_TEST

START_TEST(test_mul_negative) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-5, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_mul(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -15);
}
END_TEST

START_TEST(test_mul_both_negative) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-5, &d1);
  s21_from_int_to_decimal(-3, &d2);
  int code = s21_mul(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 15);
}
END_TEST

START_TEST(test_mul_by_zero) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(42, &d1);
  s21_from_int_to_decimal(0, &d2);
  int code = s21_mul(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 0);
}
END_TEST

START_TEST(test_mul_with_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 25;
  s21_set_power(&d1, 1);

  s21_decimal d2;
  s21_from_int_to_decimal(4, &d2);

  s21_decimal result;
  int code = s21_mul(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 10.0f, 0.01f);
}
END_TEST

START_TEST(test_mul_both_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 1;
  s21_set_power(&d1, 1);

  s21_decimal d2 = s21_decimal_get_zero();
  d2.bits[0] = 1;
  s21_set_power(&d2, 1);

  s21_decimal result;
  int code = s21_mul(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 0.01f, 0.001f);
}
END_TEST

START_TEST(test_mul_null_result) {
  s21_decimal d1, d2;
  s21_from_int_to_decimal(1, &d1);
  s21_from_int_to_decimal(2, &d2);
  int code = s21_mul(d1, d2, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_mul_overflow) {
  s21_decimal max = s21_decimal_get_max();
  s21_decimal two;
  s21_from_int_to_decimal(2, &two);
  s21_decimal result;
  int code = s21_mul(max, two, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_mul_triggers_div10_basic) {
  s21_decimal a, b, result;

  a.bits[0] = 0xFFFFFFFF;
  a.bits[1] = 0xFFFFFFFF;
  a.bits[2] = 0xFFFFFFFF;
  a.bits[3] = 0;

  b.bits[0] = 1;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (1 << 16);

  int status = s21_mul(a, b, &result);
  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_large_numbers_normalization) {
  s21_decimal a, b, result;

  a.bits[0] = 1000000000;
  a.bits[1] = 0;
  a.bits[2] = 0;
  a.bits[3] = 0;

  b.bits[0] = 1000000000;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (2 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_overflow_needs_div10) {
  s21_decimal a, b, result;

  a.bits[0] = 0x5F5E0FF9;
  a.bits[1] = 0x4B3B4CA8;
  a.bits[2] = 0x4;
  a.bits[3] = 0;

  b.bits[0] = 1000;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (3 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_div10_round_up) {
  s21_decimal a, b, result;

  a.bits[0] = 123456789;
  a.bits[1] = 0;
  a.bits[2] = 0;
  a.bits[3] = 0;

  b.bits[0] = 9999999;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (7 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_div10_round_banker) {
  s21_decimal a, b, result;

  a.bits[0] = 1000000005;
  a.bits[1] = 0;
  a.bits[2] = 0;
  a.bits[3] = (1 << 16);

  b.bits[0] = 10;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (1 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_div10_low_bits) {
  s21_decimal a, b, result;

  a.bits[0] = 0x0FFFFFFF;
  a.bits[1] = 0x0FFFFFFF;
  a.bits[2] = 0;
  a.bits[3] = (5 << 16);

  b.bits[0] = 1000;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (3 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_div10_uses_remainder) {
  s21_decimal a, b, result;

  a.bits[0] = 0xA509B3A5;
  a.bits[1] = 0x81BAD813;
  a.bits[2] = 0x3;
  a.bits[3] = (5 << 16);

  b.bits[0] = 33333;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (5 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(test_mul_div10_negative) {
  s21_decimal a, b, result;

  a.bits[0] = 0xFFFFFFFF;
  a.bits[1] = 0xFFFFFFFF;
  a.bits[2] = 0xFFFFFFFF;
  a.bits[3] = (1 << 31);

  b.bits[0] = 5;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = (1 << 16);

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
}
END_TEST

START_TEST(test_mul_overflow_error) {
  s21_decimal a, b, result;

  a.bits[0] = 0xFFFFFFFF;
  a.bits[1] = 0xFFFFFFFF;
  a.bits[2] = 0xFFFFFFFF;
  a.bits[3] = 0;

  b.bits[0] = 10;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = 0;

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_mul_negative_overflow_error) {
  s21_decimal a, b, result;

  a.bits[0] = 0xFFFFFFFF;
  a.bits[1] = 0xFFFFFFFF;
  a.bits[2] = 0xFFFFFFFF;
  a.bits[3] = (1 << 31);

  b.bits[0] = 10;
  b.bits[1] = 0;
  b.bits[2] = 0;
  b.bits[3] = 0;

  int status = s21_mul(a, b, &result);

  ck_assert_int_eq(status, 2);
}
END_TEST

// ДЕЛЕНИЕ

START_TEST(test_div_simple) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(15, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_div(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 5);
}
END_TEST

START_TEST(test_div_by_zero) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(15, &d1);
  s21_from_int_to_decimal(0, &d2);
  int code = s21_div(d1, d2, &result);
  ck_assert_int_eq(code, 3);
}
END_TEST

START_TEST(test_div_with_remainder) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(5, &d1);
  s21_from_int_to_decimal(2, &d2);
  int code = s21_div(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 2.5f, 0.01f);
}
END_TEST

START_TEST(test_div_negative) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(-15, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_div(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, -5);
}
END_TEST

START_TEST(test_div_zero_dividend) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(0, &d1);
  s21_from_int_to_decimal(5, &d2);
  int code = s21_div(d1, d2, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 0);
}
END_TEST

START_TEST(test_div_null_result) {
  s21_decimal d1, d2;
  s21_from_int_to_decimal(1, &d1);
  s21_from_int_to_decimal(2, &d2);
  int code = s21_div(d1, d2, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_div_one_by_three) {
  s21_decimal d1, d2, result;
  s21_from_int_to_decimal(1, &d1);
  s21_from_int_to_decimal(3, &d2);
  int code = s21_div(d1, d2, &result);
  ck_assert_int_eq(code, 0);

  float res_float;
  s21_from_decimal_to_float(result, &res_float);
  ck_assert_float_eq_tol(res_float, 0.333333f, 0.001f);
}
END_TEST

Suite *arithmetic_suite(void) {
  Suite *s = suite_create("Arithmetic");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_add_simple);
  tcase_add_test(tc, test_add_negative);
  tcase_add_test(tc, test_add_mixed_signs);
  tcase_add_test(tc, test_add_mixed_signs2);
  tcase_add_test(tc, test_add_cancel_to_zero);
  tcase_add_test(tc, test_add_zero);
  tcase_add_test(tc, test_add_different_power);
  tcase_add_test(tc, test_add_different_power2);
  tcase_add_test(tc, test_add_null_result);
  tcase_add_test(tc, test_add_overflow_positive);
  tcase_add_test(tc, test_add_overflow_negative);
  tcase_add_test(tc, test_sub_simple);
  tcase_add_test(tc, test_sub_negative_result);
  tcase_add_test(tc, test_sub_both_negative);
  tcase_add_test(tc, test_sub_with_power);
  tcase_add_test(tc, test_mul_large_numbers_normalization);
  tcase_add_test(tc, test_mul_overflow_needs_div10);
  tcase_add_test(tc, test_mul_div10_round_up);
  tcase_add_test(tc, test_mul_div10_round_banker);
  tcase_add_test(tc, test_mul_div10_low_bits);
  tcase_add_test(tc, test_mul_div10_uses_remainder);
  tcase_add_test(tc, test_mul_div10_negative);
  tcase_add_test(tc, test_mul_overflow_error);
  tcase_add_test(tc, test_mul_negative_overflow_error);
  tcase_add_test(tc, test_mul_triggers_div10_basic);
  tcase_add_test(tc, test_mul_simple);
  tcase_add_test(tc, test_mul_negative);
  tcase_add_test(tc, test_mul_both_negative);
  tcase_add_test(tc, test_mul_by_zero);
  tcase_add_test(tc, test_mul_with_power);
  tcase_add_test(tc, test_mul_both_power);
  tcase_add_test(tc, test_mul_null_result);
  tcase_add_test(tc, test_mul_overflow);
  tcase_add_test(tc, test_div_simple);
  tcase_add_test(tc, test_div_by_zero);
  tcase_add_test(tc, test_div_with_remainder);
  tcase_add_test(tc, test_div_negative);
  tcase_add_test(tc, test_div_zero_dividend);
  tcase_add_test(tc, test_div_null_result);
  tcase_add_test(tc, test_div_one_by_three);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = arithmetic_suite();
  SRunner *runner = srunner_create(s);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}