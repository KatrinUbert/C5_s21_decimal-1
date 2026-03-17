#include "../s21_decimal.h"
#include "test.h"

int main() {
  int number_failed;

  SRunner *sr;
  sr = srunner_create(NULL);

  /*arifmetic*/
  srunner_add_suite(sr, add_suite());
  srunner_add_suite(sr, mul_suite());
  srunner_add_suite(sr, sub_suite());
  srunner_add_suite(sr, div_suite());

  /*other*/
  srunner_add_suite(sr, floor_suite());
  srunner_add_suite(sr, negate_suite());
  srunner_add_suite(sr, round_suite());
  srunner_add_suite(sr, truncate_suite());

  /*convertors*/
  srunner_add_suite(sr, s21_from_decimal_to_float_suite());
  srunner_add_suite(sr, s21_from_decimal_to_int_suite());
  srunner_add_suite(sr, s21_from_float_to_decimal_suite());
  srunner_add_suite(sr, s21_from_int_to_decimal_suite());

  /*comparison*/
  srunner_add_suite(sr, decimal_comparison_suite());

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return number_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
