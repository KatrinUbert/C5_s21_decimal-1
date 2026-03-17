#include "test.h"

static int s21_check(s21_decimal number, s21_decimal check);

START_TEST(negate_1) {
  s21_decimal number = {{0x344, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x344, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&check);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_2) {
  s21_decimal number = {{0x344, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x344, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&number);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_3) {
  s21_decimal number = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&check);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_4) {
  s21_decimal number = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&number);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_5) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&check);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_6) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&number);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_7) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_truncate(number, &result);
  s21_set_sign(&number);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_8) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_truncate(number, &result);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_negate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(negate_9) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{2343450000, 0, 0, 0}};
  s21_set_sign(&check);
  ck_assert_int_eq(s21_negate(number, NULL), 1);
}
END_TEST

Suite *negate_suite(void) {
  Suite *s;
  TCase *tc_main;
  s = suite_create("negate_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, negate_1);
  tcase_add_test(tc_main, negate_2);
  tcase_add_test(tc_main, negate_3);
  tcase_add_test(tc_main, negate_4);
  tcase_add_test(tc_main, negate_5);
  tcase_add_test(tc_main, negate_6);
  tcase_add_test(tc_main, negate_7);
  tcase_add_test(tc_main, negate_8);
  tcase_add_test(tc_main, negate_9);

  suite_add_tcase(s, tc_main);
  return s;
}

static int s21_check(s21_decimal number, s21_decimal check) {
  for (int i = 0; i < 4; i++) {
    if (number.bits[i] != check.bits[i]) return 0;
  }
  return 1;
}
