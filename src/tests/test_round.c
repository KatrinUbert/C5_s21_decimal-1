#include "test.h"

static int s21_check(s21_decimal number, s21_decimal check);

START_TEST(round_1) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_round(number, &result), 0);

  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_2) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal result = {0};
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);

  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_3) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_4) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_5) {
  s21_decimal number = {{38, 0, 0, 0}};
  s21_decimal check = {{4, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_round(number, &result), 0);

  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_6) {
  s21_decimal number = {{38, 0, 0, 0}};
  s21_decimal check = {{4, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_7) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x295E9E1B, 0xBAC710CB, 0x68DB8, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 4);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_8) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x295E9E1B, 0xBAC710CB, 0x68DB8, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 4);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_9) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{234345, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 4);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_10) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{234345, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 4);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_11) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{23435, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 5);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_12) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{23435, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 5);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_13) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 30);
  ck_assert_int_eq(s21_round(number, &result), 1);
}
END_TEST

START_TEST(round_14) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 30);
  s21_set_sign(&number);
  ck_assert_int_eq(s21_round(number, &result), 1);
}
END_TEST

START_TEST(round_15) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x8, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_16) {
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x8, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_17) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xB5A52CBA, 0x4B82FA09, 0x4, 0x80000000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 9);
  s21_set_sign(&number);
  s21_set_sign_truncate(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_18) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xB5A52CBA, 0x4B82FA09, 0x4, 0x00000000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 9);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_19) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x78E480, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 22);
  ck_assert_int_eq(s21_round(number, &result), 0);

  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_20) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x78E480, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 22);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_21) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0x4F, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 27);
  ck_assert_int_eq(s21_round(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_22) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{79, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 27);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_round(number, &result), 0);

  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(round_23) {
  s21_decimal number = {{2343450000, 0, 0, 0}};
  ck_assert_int_eq(s21_round(number, NULL), 1);
}
END_TEST

Suite *round_suite(void) {
  Suite *s;
  TCase *tc_main;
  s = suite_create("round_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, round_1);
  tcase_add_test(tc_main, round_2);
  tcase_add_test(tc_main, round_3);
  tcase_add_test(tc_main, round_4);
  tcase_add_test(tc_main, round_5);
  tcase_add_test(tc_main, round_6);
  tcase_add_test(tc_main, round_7);
  tcase_add_test(tc_main, round_8);
  tcase_add_test(tc_main, round_9);
  tcase_add_test(tc_main, round_10);
  tcase_add_test(tc_main, round_11);
  tcase_add_test(tc_main, round_12);
  tcase_add_test(tc_main, round_13);
  tcase_add_test(tc_main, round_14);
  tcase_add_test(tc_main, round_15);
  tcase_add_test(tc_main, round_16);
  tcase_add_test(tc_main, round_17);
  tcase_add_test(tc_main, round_18);
  tcase_add_test(tc_main, round_19);
  tcase_add_test(tc_main, round_20);
  tcase_add_test(tc_main, round_21);
  tcase_add_test(tc_main, round_22);
  tcase_add_test(tc_main, round_23);

  suite_add_tcase(s, tc_main);
  return s;
}

static int s21_check(s21_decimal number, s21_decimal check) {
  for (int i = 0; i < 4; i++) {
    if (number.bits[i] != check.bits[i]) return 0;
  }
  return 1;
}
