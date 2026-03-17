#include "test.h"

START_TEST(test_from_decimal_to_int_positive_simple) {
  int output = 0;
  s21_decimal dec = {{123, 0, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, 123);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative_simple) {
  int output = 0;
  s21_decimal dec = {{123, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, -123);
}
END_TEST

START_TEST(test_from_decimal_to_int_with_scale_truncation) {
  int output = 0;
  s21_decimal dec = {{1230, 0, 0, 0x00010000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, 123);
}
END_TEST

START_TEST(test_from_decimal_to_int_with_scale_and_sign) {
  int output = 0;
  s21_decimal dec = {{1230, 0, 0, 0x80010000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, -123);
}
END_TEST

START_TEST(test_from_decimal_to_int_large_scale_rounds_to_zero) {
  int output = 0;
  s21_decimal dec = {{1, 0, 0, 0x00140000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_invalid_pointer) {
  s21_decimal dec = {{1234, 0, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, NULL), 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_invalid_scale_bits) {
  int output = 0;
  s21_decimal dec = {{1234, 0, 0, 0x3241571}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_positive) {
  int output = 0;
  s21_decimal dec = {{INT_MAX + 1u, 0, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_negative) {
  int output = 0;
  s21_decimal dec = {{(uint32_t)INT_MAX + 2, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_high_bits_nonzero) {
  int output = 0;
  s21_decimal dec = {{123, 1, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_max_int) {
  int output = 0;
  s21_decimal dec = {{INT_MAX, 0, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, INT_MAX);
}
END_TEST

START_TEST(test_from_decimal_to_int_min_int) {
  int output = 0;
  s21_decimal dec = {{(uint32_t)INT_MAX + 1, 0, 0, 0x80000000}};
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &output), 0);
  ck_assert_int_eq(output, INT_MIN);
}
END_TEST

Suite *s21_from_decimal_to_int_suite(void) {
  Suite *s = suite_create("s21_decimal conversion");
  TCase *tc = tcase_create("conversion tests");

  tcase_add_test(tc, test_from_decimal_to_int_positive_simple);
  tcase_add_test(tc, test_from_decimal_to_int_negative_simple);
  tcase_add_test(tc, test_from_decimal_to_int_with_scale_truncation);
  tcase_add_test(tc, test_from_decimal_to_int_with_scale_and_sign);
  tcase_add_test(tc, test_from_decimal_to_int_large_scale_rounds_to_zero);
  tcase_add_test(tc, test_from_decimal_to_int_invalid_pointer);
  tcase_add_test(tc, test_from_decimal_to_int_invalid_scale_bits);
  tcase_add_test(tc, test_from_decimal_to_int_overflow_positive);
  tcase_add_test(tc, test_from_decimal_to_int_overflow_negative);
  tcase_add_test(tc, test_from_decimal_to_int_high_bits_nonzero);
  tcase_add_test(tc, test_from_decimal_to_int_max_int);
  tcase_add_test(tc, test_from_decimal_to_int_min_int);

  suite_add_tcase(s, tc);
  return s;
}
