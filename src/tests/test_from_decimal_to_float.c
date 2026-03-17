#include "test.h"

START_TEST(test_positive_number) {
  s21_decimal dec = {{0x50fa5a3, 0x0, 0x0, 0x60000}};
  float expected = 84.911523f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_negative_number) {
  s21_decimal dec = {{0x7e532d, 0x0, 0x0, 0x80030000}};
  float expected = -8278.829f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_positive_zero) {
  s21_decimal dec = {{0, 0, 0, 0}};
  float expected = 0.0f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_negative_zero) {
  s21_decimal dec = {{0, 0, 0, 0x80000000}};
  float expected = -0.0f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_negative_number_with_scale) {
  s21_decimal dec = {{0x98584406, 0x4bd, 0x0, 0x800a0000}};
  float expected = -521.235125f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_large_negative_with_scale) {
  s21_decimal dec = {{0x98584406, 0x4bd, 0xf, 0x800a0000}};
  float expected = -27670116631.799f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_positive_number_with_scale) {
  s21_decimal dec = {{0x6e6402, 0x0, 0x0, 0x60000}};
  float expected = 7.234562f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_invalid_scale) {
  s21_decimal dec = {{0x5d76b2, 0x0, 0x0, 0xFF0000}};
  float actual = 1.0f;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(0.0f, actual);
  ck_assert_int_eq(1, err);
}
END_TEST

START_TEST(test_null_pointer) {
  s21_decimal dec = {{0x5f22a5, 0x0, 0x0, 0x60000}};
  int err = s21_from_decimal_to_float(dec, NULL);
  ck_assert_int_eq(1, err);
}
END_TEST

START_TEST(test_int_positive) {
  s21_decimal dec = {{10, 0, 0, 0}};
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(10.0f, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_int_negative) {
  s21_decimal dec = {{10, 0, 0, 0x80000000}};
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(-10.0f, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_string_compare_precision) {
  s21_decimal dec = {{0xbc542a, 0, 0, 0x40000}};
  float expected = 1234.2314f;
  float actual = 0;
  char str_actual[32] = {0};
  char str_expected[32] = {0};
  int err = s21_from_decimal_to_float(dec, &actual);
  sprintf(str_actual, "%.7g", actual);
  sprintf(str_expected, "%.7g", expected);
  ck_assert_str_eq(str_actual, str_expected);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_zero_scale_and_sign) {
  s21_decimal dec = {{123456, 0, 0, 0}};
  float expected = 123456.0f;
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_float_eq(expected, actual);
  ck_assert_int_eq(0, err);
}
END_TEST

START_TEST(test_max_scale) {
  s21_decimal dec = {{123456, 0, 0, 28 << 16}};
  float actual = 0;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_int_eq(0, err);
  ck_assert_float_ge(actual, 0.0f);
}
END_TEST

START_TEST(test_too_large_scale) {
  s21_decimal dec = {{123456, 0, 0, 0x200000}};
  float actual = 1.0f;
  int err = s21_from_decimal_to_float(dec, &actual);
  ck_assert_int_eq(1, err);
  ck_assert_float_eq(0.0f, actual);
}
END_TEST

Suite *s21_from_decimal_to_float_suite(void) {
  Suite *s = suite_create("s21_from_decimal_to_float");
  TCase *tc = tcase_create("core");

  tcase_add_test(tc, test_positive_number);
  tcase_add_test(tc, test_negative_number);
  tcase_add_test(tc, test_positive_zero);
  tcase_add_test(tc, test_negative_zero);
  tcase_add_test(tc, test_negative_number_with_scale);
  tcase_add_test(tc, test_large_negative_with_scale);
  tcase_add_test(tc, test_positive_number_with_scale);
  tcase_add_test(tc, test_invalid_scale);
  tcase_add_test(tc, test_null_pointer);
  tcase_add_test(tc, test_int_positive);
  tcase_add_test(tc, test_int_negative);
  tcase_add_test(tc, test_string_compare_precision);

  tcase_add_test(tc, test_zero_scale_and_sign);
  tcase_add_test(tc, test_max_scale);
  tcase_add_test(tc, test_too_large_scale);

  suite_add_tcase(s, tc);
  return s;
}
