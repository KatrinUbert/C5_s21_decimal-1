#include "test.h"

START_TEST(test_decimal_to_int_positive) {
  int output = 0;
  s21_decimal dec = {{254, 0, 0, 0}};
  int expected = 254;

  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(output, expected);
}
END_TEST

START_TEST(test_decimal_to_int_negative) {
  int output = 0;
  s21_decimal dec = {{254, 0, 0, MINUS_SIGN}};
  int expected = -254;

  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(output, expected);
}
END_TEST

START_TEST(test_decimal_to_int_with_scale) {
  int output = 0;
  s21_decimal dec = {{1234, 0, 0, SCALE_1}};
  int expected = 123;

  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(output, expected);
}
END_TEST

START_TEST(test_decimal_to_int_with_scale_and_sign) {
  int output = 0;
  s21_decimal dec = {{1234, 0, 0, SCALE_1_MINUS_SIGN}};
  int expected = -123;

  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(output, expected);
}
END_TEST

START_TEST(test_decimal_to_int_scale_too_big) {
  int output = 0;
  s21_decimal dec = {{12346789, 0, 0, SCALE_20_MINUS_SIGN}};
  int expected = 0;

  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(output, expected);
}
END_TEST

START_TEST(test_decimal_to_int_null_pointer) {
  s21_decimal dec = {{1234, 0, 0, SCALE_1_MINUS_SIGN}};
  int status = s21_from_decimal_to_int(dec, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_decimal_to_int_invalid_scale) {
  int output = 0;
  s21_decimal dec = {{1234, 0, 0, 0x3241571}};  // invalid scale bits
  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_decimal_to_int_overflow_low) {
  int output = 0;
  s21_decimal dec = {{0x90000000, 0x0, 0x0, MINUS_SIGN}};
  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_decimal_to_int_overflow_high) {
  int output = 0;
  s21_decimal dec = {{0x7FFFFFFF, 0xF, 0x0, 0}};
  int status = s21_from_decimal_to_int(dec, &output);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_int_to_decimal_positive) {
  s21_decimal dec = {0};
  int input = 12345;
  int expected_status = 0;

  int status = s21_from_int_to_decimal(input, &dec);
  ck_assert_int_eq(status, expected_status);
  ck_assert_int_eq(dec.bits[0], (uint32_t)input);
  ck_assert_int_eq(dec.bits[3], 0);
}
END_TEST

START_TEST(test_int_to_decimal_negative) {
  s21_decimal dec = {0};
  int input = -12345;
  int expected_status = 0;

  int status = s21_from_int_to_decimal(input, &dec);
  ck_assert_int_eq(status, expected_status);
  ck_assert_int_eq(dec.bits[0], (uint32_t)(-input));
  ck_assert_int_eq(dec.bits[3] & SIGN_MASK, SIGN_MASK);
}
END_TEST

START_TEST(test_int_to_decimal_zero) {
  s21_decimal dec = {{123, 456, 789, MINUS_SIGN}};
  int input = 0;
  int expected_status = 0;

  int status = s21_from_int_to_decimal(input, &dec);
  ck_assert_int_eq(status, expected_status);
  ck_assert_int_eq(dec.bits[0], 0);
  ck_assert_int_eq(dec.bits[1], 0);
  ck_assert_int_eq(dec.bits[2], 0);
  ck_assert_int_eq(dec.bits[3], 0);
}
END_TEST

START_TEST(test_int_to_decimal_null_pointer) {
  int input = 10;
  int status = s21_from_int_to_decimal(input, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

Suite *s21_from_int_to_decimal_suite(void) {
  Suite *s = suite_create("s21_decimal conversion");
  TCase *tc = tcase_create("conversion tests");

  tcase_add_test(tc, test_decimal_to_int_positive);
  tcase_add_test(tc, test_decimal_to_int_negative);
  tcase_add_test(tc, test_decimal_to_int_with_scale);
  tcase_add_test(tc, test_decimal_to_int_with_scale_and_sign);
  tcase_add_test(tc, test_decimal_to_int_scale_too_big);
  tcase_add_test(tc, test_decimal_to_int_null_pointer);
  tcase_add_test(tc, test_decimal_to_int_invalid_scale);
  tcase_add_test(tc, test_decimal_to_int_overflow_low);
  tcase_add_test(tc, test_decimal_to_int_overflow_high);

  tcase_add_test(tc, test_int_to_decimal_positive);
  tcase_add_test(tc, test_int_to_decimal_negative);
  tcase_add_test(tc, test_int_to_decimal_zero);
  tcase_add_test(tc, test_int_to_decimal_null_pointer);

  suite_add_tcase(s, tc);
  return s;
}
