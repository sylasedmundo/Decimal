#include <check.h>

#include "../s21_decimal.h"

START_TEST(test_equal_zeros) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  ck_assert_int_eq(s21_is_equal(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_equal_same) {
  s21_decimal d1 = s21_decimal_get_one();
  s21_decimal d2 = s21_decimal_get_one();
  ck_assert_int_eq(s21_is_equal(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_not_equal) {
  s21_decimal d1 = s21_decimal_get_one();
  s21_decimal d2 = s21_decimal_get_ten();
  ck_assert_int_eq(s21_is_not_equal(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_less) {
  s21_decimal d1 = s21_decimal_get_one();
  s21_decimal d2 = s21_decimal_get_ten();
  ck_assert_int_eq(s21_is_less(d1, d2), S21_TRUE);
  ck_assert_int_eq(s21_is_less(d2, d1), S21_FALSE);
}
END_TEST

START_TEST(test_greater) {
  s21_decimal d1 = s21_decimal_get_ten();
  s21_decimal d2 = s21_decimal_get_one();
  ck_assert_int_eq(s21_is_greater(d1, d2), S21_TRUE);
  ck_assert_int_eq(s21_is_greater(d2, d1), S21_FALSE);
}
END_TEST

START_TEST(test_less_or_equal) {
  s21_decimal d1 = s21_decimal_get_one();
  s21_decimal d2 = s21_decimal_get_one();
  s21_decimal d3 = s21_decimal_get_ten();
  ck_assert_int_eq(s21_is_less_or_equal(d1, d2), S21_TRUE);
  ck_assert_int_eq(s21_is_less_or_equal(d1, d3), S21_TRUE);
  ck_assert_int_eq(s21_is_less_or_equal(d3, d1), S21_FALSE);
}
END_TEST

START_TEST(test_greater_or_equal) {
  s21_decimal d1 = s21_decimal_get_ten();
  s21_decimal d2 = s21_decimal_get_one();
  s21_decimal d3 = s21_decimal_get_ten();
  ck_assert_int_eq(s21_is_greater_or_equal(d1, d2), S21_TRUE);
  ck_assert_int_eq(s21_is_greater_or_equal(d1, d3), S21_TRUE);
  ck_assert_int_eq(s21_is_greater_or_equal(d2, d1), S21_FALSE);
}
END_TEST

START_TEST(test_zero_equal_neg_zero) {
  s21_decimal d1 = s21_decimal_get_zero();
  s21_decimal d2 = s21_decimal_get_zero();
  s21_set_sign(&d2, 1);
  ck_assert_int_eq(s21_is_equal(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_negative_less_than_positive) {
  s21_decimal d1, d2;
  s21_from_int_to_decimal(-5, &d1);
  s21_from_int_to_decimal(3, &d2);
  ck_assert_int_eq(s21_is_less(d1, d2), S21_TRUE);
  ck_assert_int_eq(s21_is_greater(d2, d1), S21_TRUE);
}
END_TEST

START_TEST(test_compare_with_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 15;
  s21_set_power(&d1, 1);
  s21_decimal d2 = s21_decimal_get_zero();
  d2.bits[0] = 150;
  s21_set_power(&d2, 2);
  ck_assert_int_eq(s21_is_equal(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_compare_different_power) {
  s21_decimal d1 = s21_decimal_get_zero();
  d1.bits[0] = 15;
  s21_set_power(&d1, 1);
  s21_decimal d2 = s21_decimal_get_zero();
  d2.bits[0] = 20;
  s21_set_power(&d2, 1);
  ck_assert_int_eq(s21_is_less(d1, d2), S21_TRUE);
}
END_TEST

START_TEST(test_equal_not_equal_same) {
  s21_decimal d1, d2;
  s21_from_int_to_decimal(42, &d1);
  s21_from_int_to_decimal(42, &d2);
  ck_assert_int_eq(s21_is_not_equal(d1, d2), S21_FALSE);
}
END_TEST

Suite *comparison_suite(void) {
  Suite *s = suite_create("Comparison");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_equal_zeros);
  tcase_add_test(tc, test_equal_same);
  tcase_add_test(tc, test_not_equal);
  tcase_add_test(tc, test_less);
  tcase_add_test(tc, test_greater);
  tcase_add_test(tc, test_less_or_equal);
  tcase_add_test(tc, test_greater_or_equal);
  tcase_add_test(tc, test_zero_equal_neg_zero);
  tcase_add_test(tc, test_negative_less_than_positive);
  tcase_add_test(tc, test_compare_with_power);
  tcase_add_test(tc, test_compare_different_power);
  tcase_add_test(tc, test_equal_not_equal_same);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = comparison_suite();
  SRunner *runner = srunner_create(s);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? 0 : 1;
}