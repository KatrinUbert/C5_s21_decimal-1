#include "test.h"

START_TEST(test_div1) {
  // 79228162514264337593543950335 / 79228162514264337593543950335 = 1
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div2) {
  // 79228162514264337593543950335 / -79228162514264337593543950335 = -1
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div3) {
  // 79228162514264337593543950335 / 7922816251426433759354395033.5 = 10
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal decimal_check = {{0xA, 0x0, 0x0, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div4) {
  // 79228162514264337593543950335 / 2 = 39614081257132168796771975168
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x2, 0x0, 0x0, 0x0}};
  s21_decimal decimal_check = {{0x0, 0x0, 0x80000000, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div5) {
  // 79228162514264337593543950335 / 10 = 7922816251426433759354395033.5
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xA, 0x0, 0x0, 0x0}};
  s21_decimal decimal_check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div6) {
  // Деление на ноль
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x0, 0x0, 0x0, 0x0}};
  int code_check = DIV_BY_ZERO;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div7) {
  // Деление на очень маленькое число (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x1C0000}};
  int code_check = TOO_LARGE;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div8) {
  // Деление на отрицательное очень маленькое число (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x801C0000}};
  int code_check = TOO_LEAST;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div9) {
  // Деление максимального числа на 0.5 (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x5, 0x0, 0x0, 0x10000}};
  int code_check = TOO_LARGE;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div10) {
  // Деление максимального числа на -0.5 (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x5, 0x0, 0x0, 0x80010000}};
  int code_check = TOO_LEAST;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div11) {
  // Деление на 1.0
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xA, 0x0, 0x0, 0x10000}};
  s21_decimal decimal_check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div12) {
  // Деление на -1.0
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xA, 0x0, 0x0, 0x80010000}};
  s21_decimal decimal_check = {
      {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div13) {
  // Деление на число с масштабированием
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x3E9, 0x0, 0x0, 0x30000}};  // 1.001
  s21_decimal decimal_check = {{0xFBE878B5, 0x6170458F, 0xFFBE878B, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div14) {
  // Деление на отрицательное число с масштабированием
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x3E9, 0x0, 0x0, 0x80030000}};  // -1.001
  s21_decimal decimal_check = {
      {0xFBE878B5, 0x6170458F, 0xFFBE878B, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div15) {
  // Деление с большим масштабированием
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {
      {0x1, 0x0, 0x0, 0x1C0000}};  // 0.0000000000000000000000000001
  int code_check = TOO_LARGE;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div16) {
  // Деление отрицательного числа на положительное
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div17) {
  // Деление отрицательного числа на отрицательное
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div18) {
  // Деление на число с разными масштабами
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x10000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div19) {
  // Деление на число с разными масштабами (отрицательное)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x0, 0x80010000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div20) {
  // Деление на 0.0000000001 (проверка масштабирования)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x90000}};
  int code_check = TOO_LARGE;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div21) {
  // Деление на -0.0000000001 (проверка масштабирования)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x80090000}};
  int code_check = TOO_LEAST;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div22) {
  // Деление на 1.9999999999999999999999999999
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1FFFFFFF, 0x7C4A04C2, 0x409F9CBC, 0x1C0000}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x80000000, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div23) {
  // Деление на -1.9999999999999999999999999999
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x1FFFFFFF, 0x7C4A04C2, 0x409F9CBC, 0x801C0000}};
  s21_decimal decimal_check = {{0x1, 0x0, 0x80000000, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div24) {
  // Деление на 0.9999999999999999999999999999 (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFF, 0x3E250261, 0x204FCE5E, 0x1C0000}};
  int code_check = TOO_LARGE;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div25) {
  // Деление на -0.9999999999999999999999999999 (переполнение)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFF, 0x3E250261, 0x204FCE5E, 0x801C0000}};
  int code_check = TOO_LEAST;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div26) {
  // Деление на 7.9228162514264337593543950335 (масштабирование)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  s21_decimal decimal_check = {{0x10000000, 0x3E250261, 0x204FCE5E, 0x0}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div27) {
  // Деление на -7.9228162514264337593543950335 (масштабирование)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801C0000}};
  s21_decimal decimal_check = {
      {0x10000000, 0x3E250261, 0x204FCE5E, 0x80000000}};
  test_div(decimal1, decimal2, decimal_check);
}

START_TEST(test_div28) {
  // Деление на 0.0000000000000000000000000000 (деление на ноль)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x0, 0x0, 0x0, 0x1C0000}};
  int code_check = DIV_BY_ZERO;
  test_div_fail(decimal1, decimal2, code_check);
}

START_TEST(test_div29) {
  // Деление на -0.0000000000000000000000000000 (деление на ноль)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal decimal2 = {{0x0, 0x0, 0x0, 0x801C0000}};
  int code_check = DIV_BY_ZERO;
  test_div_fail(decimal1, decimal2, code_check);
}

Suite *div_suite(void) {
  Suite *s;
  TCase *tc_main;
  s = suite_create("div_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, test_div1);
  tcase_add_test(tc_main, test_div2);
  tcase_add_test(tc_main, test_div3);
  tcase_add_test(tc_main, test_div4);
  tcase_add_test(tc_main, test_div5);
  tcase_add_test(tc_main, test_div6);
  tcase_add_test(tc_main, test_div7);
  tcase_add_test(tc_main, test_div8);
  tcase_add_test(tc_main, test_div9);
  tcase_add_test(tc_main, test_div10);
  tcase_add_test(tc_main, test_div11);
  tcase_add_test(tc_main, test_div12);
  tcase_add_test(tc_main, test_div13);
  tcase_add_test(tc_main, test_div14);
  tcase_add_test(tc_main, test_div15);
  tcase_add_test(tc_main, test_div16);
  tcase_add_test(tc_main, test_div17);
  tcase_add_test(tc_main, test_div18);
  tcase_add_test(tc_main, test_div19);
  tcase_add_test(tc_main, test_div20);
  tcase_add_test(tc_main, test_div21);
  tcase_add_test(tc_main, test_div22);
  tcase_add_test(tc_main, test_div23);
  tcase_add_test(tc_main, test_div24);
  tcase_add_test(tc_main, test_div25);
  tcase_add_test(tc_main, test_div26);
  tcase_add_test(tc_main, test_div27);
  tcase_add_test(tc_main, test_div28);
  tcase_add_test(tc_main, test_div29);
  suite_add_tcase(s, tc_main);
  return s;
}
void test_div(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
  s21_decimal result;
  int code = s21_div(decimal1, decimal2, &result);
  ck_assert_uint_eq(check.bits[0], result.bits[0]);
  ck_assert_uint_eq(check.bits[1], result.bits[1]);
  ck_assert_uint_eq(check.bits[2], result.bits[2]);
  ck_assert_uint_eq(check.bits[3], result.bits[3]);
  ck_assert_int_eq(code, ARITHMETIC_CALCULATION_OK);
}

void test_div_fail(s21_decimal decimal1, s21_decimal decimal2, int code_check) {
  s21_decimal result;
  int code = s21_div(decimal1, decimal2, &result);
  ck_assert_int_eq(code, code_check);
}