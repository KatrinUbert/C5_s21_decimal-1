#include "test.h"

START_TEST(simple_positive_conversion) {
  float input = 6.234543f;
  s21_decimal actual = {0};
  s21_decimal expected = {{0x5f21af, 0x0, 0x0, 0x60000}};
  float result = 0.0f;
  char res_str[32], exp_str[32];
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
  s21_from_decimal_to_float(actual, &result);
  sprintf(res_str, "%.7e", result);
  sprintf(exp_str, "%.7e", input);
  ck_assert_str_eq(res_str, exp_str);
}
END_TEST

START_TEST(negative_conversion) {
  float input = -6.234543f;
  s21_decimal actual = {0};
  s21_decimal expected = {{0x5f21af, 0x0, 0x0, 0x80060000}};
  float result = 0.0f;
  char res_str[32], exp_str[32];
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
  s21_from_decimal_to_float(actual, &result);
  sprintf(res_str, "%.7e", result);
  sprintf(exp_str, "%.7e", input);
  ck_assert_str_eq(res_str, exp_str);
}
END_TEST

START_TEST(zero_conversion) {
  float input = 0.0f;
  s21_decimal actual = {{1, 2, 3, 4}};
  s21_decimal expected = {{0, 0, 0, 0}};
  float result = 1.0f;
  char res_str[32], exp_str[32];
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
  s21_from_decimal_to_float(actual, &result);
  sprintf(res_str, "%.1e", result);
  sprintf(exp_str, "%.1e", input);
  ck_assert_str_eq(res_str, exp_str);
}
END_TEST

START_TEST(small_value) {
  float input = 0.000001f;
  s21_decimal actual = {{1, 0, 0, 0x60000}};
  s21_decimal expected = {{1, 0, 0, 0x60000}};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(too_large_value) {
  float input = 1e30f;
  s21_decimal actual = {0};
  s21_decimal expected = {{0}};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 1);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(too_small_value) {
  float input = 1e-30f;
  s21_decimal actual = {{1, 1, 1, 1}};
  s21_decimal expected = {{0}};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 1);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(null_pointer_check) {
  float input = 123.456f;
  int status = s21_from_float_to_decimal(input, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(inf_value) {
  float input = INFINITY;
  s21_decimal actual = {0};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(nan_value) {
  float input = NAN;
  s21_decimal actual = {0};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(negative_zero) {
  float input = -0.0f;
  s21_decimal actual = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}};
  s21_decimal expected = {{0, 0, 0, 0}};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&actual, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(max_valid_float) {
  float input = 79228162514264337593543950335.0f;
  s21_decimal actual = {0};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(min_valid_float) {
  float input = 1e-28f;
  s21_decimal actual = {0};
  int status = s21_from_float_to_decimal(input, &actual);
  ck_assert_int_eq(status, 0);
}
END_TEST

Suite *s21_from_float_to_decimal_suite(void) {
  Suite *s = suite_create("Float to Decimal Conversion");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, simple_positive_conversion);
  tcase_add_test(tc, negative_conversion);
  tcase_add_test(tc, zero_conversion);
  tcase_add_test(tc, small_value);
  tcase_add_test(tc, too_large_value);
  tcase_add_test(tc, too_small_value);
  tcase_add_test(tc, null_pointer_check);
  tcase_add_test(tc, inf_value);
  tcase_add_test(tc, nan_value);
  tcase_add_test(tc, negative_zero);
  tcase_add_test(tc, max_valid_float);
  tcase_add_test(tc, min_valid_float);

  suite_add_tcase(s, tc);
  return s;
}
