#include "test.h"

static int s21_check(s21_decimal number, s21_decimal check);

START_TEST(truncate_1) {
  s21_decimal number = {{7897, 0, 0, 0}};
  s21_decimal check = {{7, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 3);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "ОК");
}
END_TEST

START_TEST(truncate_2) {
  s21_decimal number = {{52398734, 0, 0, 0}};
  s21_decimal check = {{5, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 7);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_3) {
  // нулевое целое число
  s21_decimal number = {{234345, 0, 0, 0}};
  s21_decimal check = {{0, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 6);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_4) {
  // отрицательное максимальное число
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal result = {0};
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_5) {
  // максимальное число
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_6) {
  // максимальное число со степенью
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0x99999999, 0x99999999, 0x19999999, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_7) {
  // отрицательное максимальное число со степенью
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0x99999999, 0x99999999, 0x19999999, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_8) {
  // отрицательное максимальное число с максимальной степенью
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0x00000007, 0x00000000, 0x00000000, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_9) {
  // максимальное число с максимальной степенью
  s21_decimal number = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0x00000007, 0x00000000, 0x00000000, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 28);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_10) {
  // целое число с нулевым хвостом
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal check = {{234345, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 4);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_11) {
  // целое число с нулевым хвостом
  s21_decimal number = {{2343450000, 0, 0, 0}};
  ck_assert_int_eq(s21_truncate(number, NULL), 1);
}
END_TEST

START_TEST(truncate_12) {
  // степень больше 28
  s21_decimal number = {{2343450000, 0, 0, 0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 30);
  ck_assert_int_eq(s21_truncate(number, &result), 1);
}
END_TEST

START_TEST(truncate_13) {
  // биты 0-15 в третьем инте не нули
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xF485787A, 0x7F29ABCA, 0x1AD, 0x80000000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 7);
  s21_set_sign(&number);
  s21_set_sign_truncate(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_14) {
  s21_decimal number = {{0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal check = {{0xF485787A, 0x7F29ABCA, 0x1AD, 0x80000000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 7);
  s21_set_sign(&number);
  s21_set_sign_truncate(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_15) {
  // степень больше 28
  s21_decimal number = {{0x1, 0x0, 0x0, 0x1C8000}};
  s21_decimal result = {0};
  s21_set_scale(&number, 200);
  ck_assert_int_eq(s21_truncate(number, &result), 1);
}
END_TEST

START_TEST(truncate_16) {
  s21_decimal number = {{0xAAAAAAAA, 0xAAAAAAAA, 0xAAAAAAAA, 0x00000}};
  s21_decimal check = {{0x11111111, 0x11111111, 0x11111111, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_17) {
  s21_decimal number = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_18) {
  s21_decimal number = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x07547FF5, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 11);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_19) {
  s21_decimal number = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 19);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_20) {
  s21_decimal number = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 19);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_21) {
  s21_decimal number = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_22) {
  s21_decimal number = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_23) {
  s21_decimal number = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x0, 0x11111111, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_24) {
  s21_decimal number = {{0x0, 0xAAAAAAAA, 0x0, 0x0}};
  s21_decimal check = {{0x0, 0x11111111, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_25) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_26) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 0);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_27) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x11111111, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_28) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x11111111, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 1);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_29) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x2, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 9);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

START_TEST(truncate_30) {
  s21_decimal number = {{0xAAAAAAAA, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x2, 0x0, 0x0, 0x0}};
  s21_decimal result = {0};
  s21_set_scale(&number, 9);
  s21_set_sign(&number);
  s21_set_sign(&check);
  ck_assert_int_eq(s21_truncate(number, &result), 0);
  ck_assert_msg(s21_check(result, check), "FAIL");
}
END_TEST

Suite *truncate_suite(void) {
  Suite *s;
  TCase *tc_main;
  s = suite_create("truncate_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, truncate_1);
  tcase_add_test(tc_main, truncate_2);
  tcase_add_test(tc_main, truncate_3);
  tcase_add_test(tc_main, truncate_4);
  tcase_add_test(tc_main, truncate_5);
  tcase_add_test(tc_main, truncate_6);
  tcase_add_test(tc_main, truncate_7);
  tcase_add_test(tc_main, truncate_8);
  tcase_add_test(tc_main, truncate_9);
  tcase_add_test(tc_main, truncate_10);
  tcase_add_test(tc_main, truncate_11);
  tcase_add_test(tc_main, truncate_12);
  tcase_add_test(tc_main, truncate_13);
  tcase_add_test(tc_main, truncate_14);
  tcase_add_test(tc_main, truncate_15);
  tcase_add_test(tc_main, truncate_16);
  tcase_add_test(tc_main, truncate_17);
  tcase_add_test(tc_main, truncate_18);
  tcase_add_test(tc_main, truncate_19);
  tcase_add_test(tc_main, truncate_20);
  tcase_add_test(tc_main, truncate_21);
  tcase_add_test(tc_main, truncate_22);
  tcase_add_test(tc_main, truncate_23);
  tcase_add_test(tc_main, truncate_24);
  tcase_add_test(tc_main, truncate_25);
  tcase_add_test(tc_main, truncate_26);
  tcase_add_test(tc_main, truncate_27);
  tcase_add_test(tc_main, truncate_28);
  tcase_add_test(tc_main, truncate_29);
  tcase_add_test(tc_main, truncate_30);
  suite_add_tcase(s, tc_main);
  return s;
}

static int s21_check(s21_decimal number, s21_decimal check) {
  for (int i = 0; i < 4; i++) {
    if (number.bits[i] != check.bits[i]) return 0;
  }
  return 1;
}
