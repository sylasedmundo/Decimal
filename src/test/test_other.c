#include <check.h>

#include "../s21_decimal.h"

START_TEST(test_compare_mantissa_equal) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 42;
  d2.bits[0] = 42;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 0);
}
END_TEST

START_TEST(test_compare_mantissa_greater_bits0) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 100;
  d2.bits[0] = 50;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 1);
}
END_TEST

START_TEST(test_compare_mantissa_less_bits0) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 1;
  d2.bits[0] = 999;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), -1);
}
END_TEST

START_TEST(test_compare_mantissa_greater_bits1) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 5;
  d2.bits[0] = 5;
  d1.bits[1] = 2;
  d2.bits[1] = 1;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 1);
}
END_TEST

START_TEST(test_compare_mantissa_less_bits1) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 5;
  d2.bits[0] = 5;
  d1.bits[1] = 0;
  d2.bits[1] = 1;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), -1);
}
END_TEST

START_TEST(test_compare_mantissa_greater_bits2) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 1;
  d2.bits[0] = 1;
  d1.bits[1] = 1;
  d2.bits[1] = 1;
  d1.bits[2] = 5;
  d2.bits[2] = 3;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 1);
}
END_TEST

START_TEST(test_compare_mantissa_less_bits2) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[2] = 1;
  d2.bits[2] = 2;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), -1);
}
END_TEST

START_TEST(test_compare_mantissa_all_zero) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 0);
}
END_TEST

START_TEST(test_compare_mantissa_ignores_bits3) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  d1.bits[0] = 7;
  d2.bits[0] = 7;
  d1.bits[3] = 0x80020000;
  d2.bits[3] = 0x00000000;
  ck_assert_int_eq(s21_compare_mantissa(d1, d2), 0);
}
END_TEST

START_TEST(test_compare_mantissa_max) {
  s21_decimal max = s21_decimal_get_max();
  s21_decimal d2 = s21_decimal_get_zero();
  ck_assert_int_eq(s21_compare_mantissa(max, d2), 1);
  ck_assert_int_eq(s21_compare_mantissa(d2, max), -1);
  ck_assert_int_eq(s21_compare_mantissa(max, max), 0);
}
END_TEST

START_TEST(test_truncate_positive) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 1234;
  s21_set_power(&src, 2);
  s21_decimal result;
  int code = s21_truncate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 12);
}
END_TEST

START_TEST(test_truncate_negative) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 1234;
  s21_set_power(&src, 2);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_truncate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -12);
}
END_TEST

START_TEST(test_truncate_no_fraction) {
  s21_decimal src;
  s21_from_int_to_decimal(42, &src);
  s21_decimal result;
  int code = s21_truncate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 42);
}
END_TEST

START_TEST(test_truncate_zero) {
  s21_decimal src = s21_decimal_get_zero();
  s21_decimal result;
  int code = s21_truncate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(res_int, 0);
}
END_TEST

START_TEST(test_truncate_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int code = s21_truncate(src, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_truncate_small_fraction) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 9;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_truncate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 0);
}
END_TEST

START_TEST(test_negate_positive) {
  s21_decimal src;
  s21_from_int_to_decimal(42, &src);
  s21_decimal result;
  s21_negate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -42);
}
END_TEST

START_TEST(test_negate_negative) {
  s21_decimal src;
  s21_from_int_to_decimal(-42, &src);
  s21_decimal result;
  s21_negate(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 42);
}
END_TEST

START_TEST(test_negate_zero) {
  s21_decimal src = s21_decimal_get_zero();
  s21_decimal result;
  int code = s21_negate(src, &result);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_negate_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int code = s21_negate(src, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_floor_positive) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 37;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_floor(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 3);
}
END_TEST

START_TEST(test_floor_negative) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 37;
  s21_set_power(&src, 1);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_floor(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -4);
}
END_TEST

START_TEST(test_floor_negative_whole) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 20;
  s21_set_power(&src, 1);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_floor(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -2);
}
END_TEST

START_TEST(test_floor_positive_whole) {
  s21_decimal src;
  s21_from_int_to_decimal(5, &src);
  s21_decimal result;
  s21_floor(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 5);
}
END_TEST

START_TEST(test_floor_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int code = s21_floor(src, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_floor_negative_small) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 1;
  s21_set_power(&src, 1);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_floor(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -1);
}
END_TEST

START_TEST(test_round_up) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 36;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 4);
}
END_TEST

START_TEST(test_round_down) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 34;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 3);
}
END_TEST

START_TEST(test_round_half_even_down) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 25;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 2);
}
END_TEST

START_TEST(test_round_half_even_up) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 35;
  s21_set_power(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 4);
}
END_TEST

START_TEST(test_round_negative) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 36;
  s21_set_power(&src, 1);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -4);
}
END_TEST

START_TEST(test_round_negative_half) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 25;
  s21_set_power(&src, 1);
  s21_set_sign(&src, 1);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, -2);
}
END_TEST

START_TEST(test_round_whole) {
  s21_decimal src;
  s21_from_int_to_decimal(7, &src);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 7);
}
END_TEST

START_TEST(test_round_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int code = s21_round(src, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_round_251) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 251;
  s21_set_power(&src, 2);
  s21_decimal result;
  s21_round(src, &result);
  int res_int;
  s21_from_decimal_to_int(result, &res_int);
  ck_assert_int_eq(res_int, 3);
}
END_TEST

Suite *other_suite(void) {
  Suite *s = suite_create("Other");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_compare_mantissa_equal);
  tcase_add_test(tc, test_compare_mantissa_greater_bits0);
  tcase_add_test(tc, test_compare_mantissa_less_bits0);
  tcase_add_test(tc, test_compare_mantissa_greater_bits1);
  tcase_add_test(tc, test_compare_mantissa_less_bits1);
  tcase_add_test(tc, test_compare_mantissa_greater_bits2);
  tcase_add_test(tc, test_compare_mantissa_less_bits2);
  tcase_add_test(tc, test_compare_mantissa_all_zero);
  tcase_add_test(tc, test_compare_mantissa_ignores_bits3);
  tcase_add_test(tc, test_compare_mantissa_max);
  tcase_add_test(tc, test_truncate_positive);
  tcase_add_test(tc, test_truncate_negative);
  tcase_add_test(tc, test_truncate_no_fraction);
  tcase_add_test(tc, test_truncate_zero);
  tcase_add_test(tc, test_truncate_null);
  tcase_add_test(tc, test_truncate_small_fraction);
  tcase_add_test(tc, test_negate_positive);
  tcase_add_test(tc, test_negate_negative);
  tcase_add_test(tc, test_negate_zero);
  tcase_add_test(tc, test_negate_null);
  tcase_add_test(tc, test_floor_positive);
  tcase_add_test(tc, test_floor_negative);
  tcase_add_test(tc, test_floor_negative_whole);
  tcase_add_test(tc, test_floor_positive_whole);
  tcase_add_test(tc, test_floor_null);
  tcase_add_test(tc, test_floor_negative_small);
  tcase_add_test(tc, test_round_up);
  tcase_add_test(tc, test_round_down);
  tcase_add_test(tc, test_round_half_even_down);
  tcase_add_test(tc, test_round_half_even_up);
  tcase_add_test(tc, test_round_negative);
  tcase_add_test(tc, test_round_negative_half);
  tcase_add_test(tc, test_round_whole);
  tcase_add_test(tc, test_round_null);
  tcase_add_test(tc, test_round_251);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = other_suite();
  SRunner *runner = srunner_create(s);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}