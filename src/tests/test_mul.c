#include "test.h"

START_TEST(test_mul1) {
  // 7.9228162514264337593543950335 * 7.8228162514264337593543950335
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  s21_decimal decimal2 = {{0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 0x1C0000}};
  s21_decimal check = {{0xE07921C7, 0x3FD7ABE1, 0xC8439BCC, 0x1B0000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul2) {
  // 7.9228162514264337593543950335 * -0.8228162514264337593543950335
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  s21_decimal decimal2 = {{0x4F63FFFF, 0xBB0D25CF, 0x1A962D2F, 0x801C0000}};
  s21_decimal check = {{0x23B23CAE, 0xEC60363A, 0xD2A415FA, 0x801C0000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul3) {
  // -7.000000000000025 * -0.00000000000005
  s21_decimal decimal1 = {{0x816D8019, 0x18DE76, 0x0, 0x800F0000}};
  s21_decimal decimal2 = {{0x5, 0x0, 0x0, 0x800E0000}};
  s21_decimal check = {{0x40B6C00C, 0xC6F3B, 0x0, 0x1C0000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul4) {
  // -7922816251426.4337593543950335 * 78228162514264.337593543950335
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80100000}};
  s21_decimal decimal2 = {{0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 0xF0000}};
  s21_decimal check = {{0xE07921C7, 0x3FD7ABE1, 0xC8439BCC, 0x80020000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul5) {
  // -79228162514264.337593543950335 * 782281625142643.37593543950335
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800F0000}};
  s21_decimal decimal2 = {{0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 0xE0000}};
  s21_decimal check = {{0xE07921C7, 0x3FD7ABE1, 0xC8439BCC, 0x80000000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul6) {
  // 5.0 * 4.5
  s21_decimal decimal1 = {{0x32, 0x0, 0x0, 0x10000}};
  s21_decimal decimal2 = {{0x2D, 0x0, 0x0, 0x10000}};
  s21_decimal check = {{0x8CA, 0x0, 0x0, 0x20000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul7) {
  // 7.9228162514264337593543950335 * 0.00000
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  s21_decimal decimal2 = {{0x0, 0x0, 0x0, 0x50000}};
  s21_decimal check = {{0x0, 0x0, 0x0, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul8) {
  // 7922816251426433759354395032.8 * 10.000000000000000000000000001 (overflow)
  s21_decimal decimal1 = {{0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal decimal2 = {{0x10000001, 0x3E250261, 0x204FCE5E, 0x1B0000}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul9) {
  // -7922816251426433759354395032.7 * 10.000000000000000000000000001
  s21_decimal decimal1 = {{0xFFFFFFF7, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000}};
  s21_decimal decimal2 = {{0x10000001, 0x3E250261, 0x204FCE5E, 0x1B0000}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul10) {
  // 26409387504754779197847983445 * 26409387504754779197847983445 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul11) {
  // 26409387504754779197847983445 * 1.9999999999999999999999999000
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x1FFFFC18, 0x7C4A04C2, 0x409F9CBC, 0x1C0000}};
  s21_decimal check = {{0xAAAAA059, 0xAAAAAAAA, 0xAAAAAAAA, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul12) {
  // 26409387504754779197847983445 * 1
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x0}};
  s21_decimal check = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul13) {
  // 26409387504754779197847983445 * 0.5
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x5, 0x0, 0x0, 0x10000}};
  s21_decimal check = {{0xAAAAAAAA, 0xAAAAAAAA, 0x2AAAAAAA, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul14) {
  // 26409387504754779197847983445 * 8 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x8, 0x0, 0x0, 0x0}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul15) {
  // 26409387504754779197847983445 * 79228162514264337593543950335 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul16) {
  // 26409387504754779197847983445 * -0
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x0, 0x0, 0x0, 0x80000000}};
  s21_decimal check = {{0x0, 0x0, 0x0, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul17) {
  // 26409387504754779197847983445 * 0.0000000000000000000000000001
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x1, 0x0, 0x0, 0x1C0000}};
  s21_decimal check = {{0x55555555, 0x55555555, 0x55555555, 0x1C0000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul18) {
  // -26409387504754779197847983445 * 1.9999999999999999999999999000
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x80000000}};
  s21_decimal decimal2 = {{0x1FFFFC18, 0x7C4A04C2, 0x409F9CBC, 0x1C0000}};
  s21_decimal check = {{0xAAAAA059, 0xAAAAAAAA, 0xAAAAAAAA, 0x80000000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul19) {
  // 26409387498605864508043122005 * 1.9999999999999999999999999000
  s21_decimal decimal1 = {{0x55555555, 0x0, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x1FFFFC18, 0x7C4A04C2, 0x409F9CBC, 0x1C0000}};
  s21_decimal check = {{0xAAAAA059, 0x0, 0xAAAAAAAA, 0x0}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul20) {
  // -26409387498605864508043122005 * 1.9999999999999999999999999000
  s21_decimal decimal1 = {{0x55555555, 0x0, 0x55555555, 0x80000000}};
  s21_decimal decimal2 = {{0x1FFFFC18, 0x7C4A04C2, 0x409F9CBC, 0x1C0000}};
  s21_decimal check = {{0xAAAAA059, 0x0, 0xAAAAAAAA, 0x80000000}};
  test_mul(decimal1, decimal2, check);
}

START_TEST(test_mul21) {
  // -0.0000000000000025 * -0.0000000000000005 (too small)
  s21_decimal decimal1 = {{0x19, 0x0, 0x0, 0x80100000}};
  s21_decimal decimal2 = {{0x5, 0x0, 0x0, 0x80100000}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul22) {
  // 792281625142643.37593543950335 * -782281625142643.37593543950335 (overflow)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xE0000}};
  s21_decimal decimal2 = {{0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 0x800E0000}};
  int check = TOO_LEAST;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul23) {
  // 792281625142643.37593543950335 * 782281625142643.37593543950335 (overflow)
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xE0000}};
  s21_decimal decimal2 = {{0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 0xE0000}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul24) {
  // 26409387504754779197847983445 * 400435217312910.10886274103770 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x4F4FB9DA, 0xC076B0FB, 0x8163398E, 0xE0000}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul25) {
  // -26409387504754779197847983445 * 400435217312910.10886274103770 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x55555555, 0x55555555, 0x80000000}};
  s21_decimal decimal2 = {{0x4F4FB9DA, 0xC076B0FB, 0x8163398E, 0xE0000}};
  int check = TOO_LEAST;
  test_mul_fail(decimal1, decimal2, check);
}

START_TEST(test_mul26) {
  // 26409387498605864508043122005 * 400435217312910.10886274103770 (overflow)
  s21_decimal decimal1 = {{0x55555555, 0x0, 0x55555555, 0x0}};
  s21_decimal decimal2 = {{0x4F4FB9DA, 0xC076B0FB, 0x8163398E, 0xE0000}};
  int check = TOO_LARGE;
  test_mul_fail(decimal1, decimal2, check);
}
END_TEST

Suite *mul_suite(void) {
  Suite *s;
  TCase *tc_main;

  s = suite_create("mul_suite");
  tc_main = tcase_create("Core");
  tcase_add_test(tc_main, test_mul1);
  tcase_add_test(tc_main, test_mul2);
  tcase_add_test(tc_main, test_mul3);
  tcase_add_test(tc_main, test_mul4);
  tcase_add_test(tc_main, test_mul5);
  tcase_add_test(tc_main, test_mul6);
  tcase_add_test(tc_main, test_mul7);
  tcase_add_test(tc_main, test_mul8);
  tcase_add_test(tc_main, test_mul9);
  tcase_add_test(tc_main, test_mul10);
  tcase_add_test(tc_main, test_mul11);
  tcase_add_test(tc_main, test_mul12);
  tcase_add_test(tc_main, test_mul13);
  tcase_add_test(tc_main, test_mul14);
  tcase_add_test(tc_main, test_mul15);
  tcase_add_test(tc_main, test_mul16);
  tcase_add_test(tc_main, test_mul17);
  tcase_add_test(tc_main, test_mul18);
  tcase_add_test(tc_main, test_mul19);
  tcase_add_test(tc_main, test_mul20);
  tcase_add_test(tc_main, test_mul21);
  tcase_add_test(tc_main, test_mul22);
  tcase_add_test(tc_main, test_mul23);
  tcase_add_test(tc_main, test_mul24);
  tcase_add_test(tc_main, test_mul25);
  tcase_add_test(tc_main, test_mul26);

  suite_add_tcase(s, tc_main);
  return s;
}

void test_mul(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
  s21_decimal result;
  int code = s21_mul(decimal1, decimal2, &result);
  ck_assert_int_eq(code, ARITHMETIC_CALCULATION_OK);
  ck_assert_uint_eq(check.bits[0], result.bits[0]);
  ck_assert_uint_eq(check.bits[1], result.bits[1]);
  ck_assert_uint_eq(check.bits[2], result.bits[2]);
  ck_assert_uint_eq(check.bits[3], result.bits[3]);
}

void test_mul_fail(s21_decimal decimal1, s21_decimal decimal2, int code_check) {
  s21_decimal result;
  int code = s21_mul(decimal1, decimal2, &result);
  ck_assert_int_eq(code, code_check);
}
