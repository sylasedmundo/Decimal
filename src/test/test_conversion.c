#include <check.h>
#include <math.h>

#include "../s21_decimal.h"

START_TEST(test_from_int_positive) {
  s21_decimal dst;
  int result = s21_from_int_to_decimal(42, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(dst.bits[0], 42);
  ck_assert_int_eq(s21_decimal_get_sign(dst), 0);
}
END_TEST

START_TEST(test_from_int_negative) {
  s21_decimal dst;
  int result = s21_from_int_to_decimal(-42, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(dst.bits[0], 42);
  ck_assert_int_eq(s21_decimal_get_sign(dst), 1);
}
END_TEST

START_TEST(test_from_int_zero) {
  s21_decimal dst;
  int result = s21_from_int_to_decimal(0, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(dst.bits[0], 0);
  ck_assert_int_eq(s21_int128_binary_equal_zero(dst), 1);
}
END_TEST

START_TEST(test_from_int_null) {
  int result = s21_from_int_to_decimal(42, NULL);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_from_int_max) {
  s21_decimal dst;
  int result = s21_from_int_to_decimal(2147483647, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  int back;
  s21_from_decimal_to_int(dst, &back);
  ck_assert_int_eq(back, 2147483647);
}
END_TEST

START_TEST(test_from_int_min) {
  s21_decimal dst;
  int result = s21_from_int_to_decimal(-2147483648, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  int back;
  s21_from_decimal_to_int(dst, &back);
  ck_assert_int_eq(back, -2147483648);
}
END_TEST

START_TEST(test_to_int_positive) {
  s21_decimal src;
  s21_from_int_to_decimal(42, &src);
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(dst, 42);
}
END_TEST

START_TEST(test_to_int_truncate) {
  s21_decimal src = s21_decimal_get_zero();
  src.bits[0] = 1234;
  s21_decimal_set_power(&src, 2);
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(dst, 12);
}
END_TEST

START_TEST(test_to_int_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int result = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_to_int_overflow) {
  s21_decimal src = s21_decimal_get_max();
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_from_float_simple) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(3.14f, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  float back;
  s21_from_decimal_to_float(dst, &back);
  ck_assert_float_eq_tol(back, 3.14f, 0.01f);
}
END_TEST

START_TEST(test_from_float_negative) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(-2.5f, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(s21_decimal_get_sign(dst), 1);
}
END_TEST

START_TEST(test_from_float_too_small) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(1e-29f, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_from_float_zero) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(0.0f, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_int_eq(s21_is_zero(dst), 1);
}
END_TEST

START_TEST(test_from_float_null) {
  int result = s21_from_float_to_decimal(1.0f, NULL);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_from_float_inf) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(1.0f / 0.0f, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_from_float_nan) {
  s21_decimal dst;
  int result = s21_from_float_to_decimal(NAN, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_to_float_simple) {
  s21_decimal src;
  s21_from_int_to_decimal(42, &src);
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_float_eq(dst, 42.0f);
}
END_TEST

START_TEST(test_to_float_null) {
  s21_decimal src;
  s21_from_int_to_decimal(1, &src);
  int result = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(result, S21_CONVERSION_ERROR);
}
END_TEST

START_TEST(test_to_float_negative) {
  s21_decimal src;
  s21_from_int_to_decimal(-100, &src);
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, S21_CONVERSION_OK);
  ck_assert_float_eq(dst, -100.0f);
}
END_TEST

Suite *conversion_suite(void) {
  Suite *s = suite_create("Conversion");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_from_int_positive);
  tcase_add_test(tc, test_from_int_negative);
  tcase_add_test(tc, test_from_int_zero);
  tcase_add_test(tc, test_from_int_null);
  tcase_add_test(tc, test_from_int_max);
  tcase_add_test(tc, test_from_int_min);
  tcase_add_test(tc, test_to_int_positive);
  tcase_add_test(tc, test_to_int_truncate);
  tcase_add_test(tc, test_to_int_null);
  tcase_add_test(tc, test_to_int_overflow);
  tcase_add_test(tc, test_from_float_simple);
  tcase_add_test(tc, test_from_float_negative);
  tcase_add_test(tc, test_from_float_too_small);
  tcase_add_test(tc, test_from_float_zero);
  tcase_add_test(tc, test_from_float_null);
  tcase_add_test(tc, test_from_float_inf);
  tcase_add_test(tc, test_from_float_nan);
  tcase_add_test(tc, test_to_float_simple);
  tcase_add_test(tc, test_to_float_null);
  tcase_add_test(tc, test_to_float_negative);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = conversion_suite();
  SRunner *runner = srunner_create(s);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}