#include "test.h"

START_TEST(test_is_equal_basic) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_equal_diff_values) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{124u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_equal_diff_sign) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0x80000000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_equal_same_sign_diff_values) {
  s21_decimal a = {{123u, 0u, 0u, 0x80000000u}};
  s21_decimal b = {{124u, 0u, 0u, 0x80000000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_equal_zero) {
  s21_decimal a = {{0u, 0u, 0u, 0u}};
  s21_decimal b = {{0u, 0u, 0u, 0x80000000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_equal_max_scale) {
  s21_decimal a = {{123u, 0u, 0u, 0x001C0000u}};
  s21_decimal b = {{123000000u, 0u, 0u, 0x001C0000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_not_equal_basic) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{456u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_not_equal_same) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_not_equal_diff_scale) {
  s21_decimal a = {{123u, 0u, 0u, 0x00010000u}};
  s21_decimal b = {{123u, 0u, 0u, 0x00020000u}};
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_basic) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{456u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_negative) {
  s21_decimal a = {{456u, 0u, 0u, 0x80000000u}};
  s21_decimal b = {{123u, 0u, 0u, 0x80000000u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_diff_sign_fn) {
  s21_decimal a = U_DECIMAL_SIGN(123u, 0u, 0u, 1u);
  s21_decimal b = U_DECIMAL(123u, 0u, 0u, 0u);
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_scale_diff) {
  s21_decimal a = {{123u, 0u, 0u, 0x00010000u}};
  s21_decimal b = {{1234u, 0u, 0u, 0x00020000u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_large_values) {
  s21_decimal a = {{0u, 1u, 0u, 0u}};
  s21_decimal b = {{0u, 0u, 1u, 0u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_or_equal_eq) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_or_equal_less) {
  s21_decimal a = {{122u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_or_equal_scale) {
  s21_decimal a = {{12340u, 0u, 0u, 0x00030000u}};
  s21_decimal b = {{12345u, 0u, 0u, 0x00030000u}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_basic) {
  s21_decimal a = {{456u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_negative) {
  s21_decimal a = {{123u, 0u, 0u, 0x80000000u}};
  s21_decimal b = {{456u, 0u, 0u, 0x80000000u}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_diff_scale) {
  s21_decimal a = {{12345u, 0u, 0u, 0x00010000u}};
  s21_decimal b = {{1234u, 0u, 0u, 0x00020000u}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_or_equal_eq) {
  s21_decimal a = {{123u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_or_equal_greater) {
  s21_decimal a = {{124u, 0u, 0u, 0u}};
  s21_decimal b = {{123u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_or_equal_scale) {
  s21_decimal a = {{12345u, 0u, 0u, 0x00030000u}};
  s21_decimal b = {{12340u, 0u, 0u, 0x00030000u}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_edge_max_values) {
  s21_decimal max1 = {{UINT_MAX, UINT_MAX, UINT_MAX, 0u}};
  s21_decimal max2 = {{UINT_MAX, UINT_MAX, UINT_MAX, 0u}};
  ck_assert_int_eq(s21_is_equal(max1, max2), 1);
}
END_TEST

START_TEST(test_edge_min_values) {
  s21_decimal min1 = U_DECIMAL_SIGN(1u, 0u, 0u, 1u);
  s21_decimal min2 = U_DECIMAL_SIGN(1u, 0u, 0u, 1u);
  ck_assert_int_eq(s21_is_equal(min1, min2), 1);
}
END_TEST

START_TEST(test_edge_scale_overflow) {
  s21_decimal a = {{123u, 0u, 0u, 0x001C0000u}};
  s21_decimal b = {{123u, 0u, 0u, 0x001D0000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_diff_scales_equal) {
  s21_decimal a = {{12345u, 0u, 0u, 0x00030000u}};
  s21_decimal b = {{123450u, 0u, 0u, 0x00040000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_diff_scales_less) {
  s21_decimal a = {{12340u, 0u, 0u, 0x00030000u}};
  s21_decimal b = {{12345u, 0u, 0u, 0x00030000u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_diff_scales_greater) {
  s21_decimal a = {{12345u, 0u, 0u, 0x00030000u}};
  s21_decimal b = {{12340u, 0u, 0u, 0x00030000u}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_negative_zero_equal) {
  s21_decimal a = U_DECIMAL_SIGN(0u, 0u, 0u, 1u);
  s21_decimal b = U_DECIMAL(0u, 0u, 0u, 0u);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_negative_zero_less) {
  s21_decimal a = U_DECIMAL_SIGN(0u, 0u, 0u, 1u);
  s21_decimal b = {{1u, 0u, 0u, 0u}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_large_scale_diff) {
  s21_decimal a = {{123u, 0u, 0u, 0x00140000u}};
  s21_decimal b = {{123u, 0u, 0u, 0x00120000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(test_middle_values) {
  s21_decimal a = {{123456u, 7890u, 0u, 0x00050000u}};
  s21_decimal b = {{1234560u, 78900u, 0u, 0x00060000u}};
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_compare_extremes) {
  s21_decimal max = {{UINT_MAX, UINT_MAX, UINT_MAX, 0u}};
  s21_decimal min = U_DECIMAL_SIGN(1u, 0u, 0u, 1u);
  ck_assert_int_eq(s21_is_less(min, max), 1);
}
END_TEST

Suite *decimal_comparison_suite(void) {
  Suite *s;
  TCase *tc_core, *tc_edges, *tc_scales, *tc_negatives;

  s = suite_create("Decimal Comparison");

  tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_is_equal_basic);
  tcase_add_test(tc_core, test_is_equal_diff_values);
  tcase_add_test(tc_core, test_is_not_equal_basic);
  tcase_add_test(tc_core, test_is_not_equal_same);
  tcase_add_test(tc_core, test_is_less_basic);
  tcase_add_test(tc_core, test_is_less_or_equal_eq);
  tcase_add_test(tc_core, test_is_less_or_equal_less);
  tcase_add_test(tc_core, test_is_greater_basic);
  tcase_add_test(tc_core, test_is_greater_or_equal_eq);
  tcase_add_test(tc_core, test_is_greater_or_equal_greater);
  suite_add_tcase(s, tc_core);

  tc_negatives = tcase_create("Negative Numbers");
  tcase_add_test(tc_negatives, test_is_equal_diff_sign);
  tcase_add_test(tc_negatives, test_is_equal_same_sign_diff_values);
  tcase_add_test(tc_negatives, test_is_less_negative);
  tcase_add_test(tc_negatives, test_is_less_diff_sign_fn);
  tcase_add_test(tc_negatives, test_is_greater_negative);
  tcase_add_test(tc_negatives, test_negative_zero_equal);
  tcase_add_test(tc_negatives, test_negative_zero_less);
  suite_add_tcase(s, tc_negatives);

  tc_scales = tcase_create("Scale Handling");
  tcase_add_test(tc_scales, test_is_equal_max_scale);
  tcase_add_test(tc_scales, test_is_not_equal_diff_scale);
  tcase_add_test(tc_scales, test_is_less_scale_diff);
  tcase_add_test(tc_scales, test_is_greater_diff_scale);
  tcase_add_test(tc_scales, test_is_less_or_equal_scale);
  tcase_add_test(tc_scales, test_is_greater_or_equal_scale);
  tcase_add_test(tc_scales, test_diff_scales_equal);
  tcase_add_test(tc_scales, test_diff_scales_less);
  tcase_add_test(tc_scales, test_diff_scales_greater);
  tcase_add_test(tc_scales, test_large_scale_diff);
  tcase_add_test(tc_scales, test_middle_values);
  suite_add_tcase(s, tc_scales);

  tc_edges = tcase_create("Edge Cases");
  tcase_add_test(tc_edges, test_edge_max_values);
  tcase_add_test(tc_edges, test_edge_min_values);
  tcase_add_test(tc_edges, test_is_equal_zero);
  tcase_add_test(tc_edges, test_edge_scale_overflow);
  tcase_add_test(tc_edges, test_is_less_large_values);
  tcase_add_test(tc_edges, test_compare_extremes);
  suite_add_tcase(s, tc_edges);

  return s;
}
