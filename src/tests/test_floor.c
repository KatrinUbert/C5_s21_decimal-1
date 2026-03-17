#include "test.h"

static int s21_check(s21_decimal number, s21_decimal check);

START_TEST(floor_1) {
  s21_decimal number = {{344, 0, 0, 0}};
  s21_decimal check = {{34, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_2) {
  s21_decimal number = {{344, 0, 0, 0}};
  s21_decimal check = {{35, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_3) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x9DB22D0E, 0x4BC6A7EF, 0x418937, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 3);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_4) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x9DB22D0F, 0x4BC6A7EF, 0x418937, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 3);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_5) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 30);
  s21_set_sign(&number);
  ck_assert_int_eq(s21_floor(number, &result), 1);
}
END_TEST

START_TEST(floor_6) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 30);
  ck_assert_int_eq(s21_floor(number, &result), 1);
}
END_TEST

START_TEST(floor_7) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  ck_assert_int_eq(s21_floor(number, NULL), 1);
}
END_TEST

START_TEST(floor_8) {
  s21_decimal number = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_9) {
  s21_decimal number = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x0, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_10) {
  s21_decimal number = {{22, 0, 0, 0}};
  s21_decimal check = {{2, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_11) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_12) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_13) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x99999999, 0x99999999, 0x19999999, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_14) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_15) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x7, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_16) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x8, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_17) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x28F5C28F, 0xF5C28F5C, 0x28F5C28, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 2);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_18) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x28F5C290, 0xF5C28F5C, 0x28F5C28, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 2);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_19) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x4F, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 27);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(floor_20) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x50, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 27);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_floor(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

Suite *floor_suite(void) {
  Suite *s;
  TCase *tc_main;
  s = suite_create("floor_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, floor_1);
  tcase_add_test(tc_main, floor_2);
  tcase_add_test(tc_main, floor_3);
  tcase_add_test(tc_main, floor_4);
  tcase_add_test(tc_main, floor_5);
  tcase_add_test(tc_main, floor_6);
  tcase_add_test(tc_main, floor_7);
  tcase_add_test(tc_main, floor_8);
  tcase_add_test(tc_main, floor_9);
  tcase_add_test(tc_main, floor_10);
  tcase_add_test(tc_main, floor_11);
  tcase_add_test(tc_main, floor_12);
  tcase_add_test(tc_main, floor_13);
  tcase_add_test(tc_main, floor_14);
  tcase_add_test(tc_main, floor_15);
  tcase_add_test(tc_main, floor_16);
  tcase_add_test(tc_main, floor_17);
  tcase_add_test(tc_main, floor_18);
  tcase_add_test(tc_main, floor_19);
  tcase_add_test(tc_main, floor_20);

  suite_add_tcase(s, tc_main);
  return s;
}
static int s21_check(s21_decimal number, s21_decimal check) {
  for (int i = 0; i < 4; i++) {
    if (number.bits[i] != check.bits[i]) return 0;
  }
  return 1;
}
