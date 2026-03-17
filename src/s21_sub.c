#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int error = 0;
  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int sign_res = 0;
  s21_zeroing(result);
  s21_big_decimal bigdec1 = {0};
  s21_big_decimal bigdec2 = {0};
  s21_dec_to_big_dec(value_1, &bigdec1);
  s21_dec_to_big_dec(value_2, &bigdec2);
  normalize_decimals(&bigdec1, &bigdec2);
  int compare = compare_numbers_big(bigdec1, bigdec2);
  if (sign1 == 0 && sign2 == 0) {
    if (compare < 0) {
      sign_res = 1;
      error = bitwise_subtraction(bigdec2, bigdec1, result, sign_res);
    } else {
      error = bitwise_subtraction(bigdec1, bigdec2, result, sign_res);
    }
  } else if (sign1 == 1 && sign2 == 0) {
    set_sign(&value_1, 0);
    error = s21_add(value_1, value_2, result);
    if (error == 1) error = 2;
    set_sign(result, 1);
  } else if (sign1 == 1 && sign2 == 1) {
    set_sign(&value_1, 0);
    set_sign(&value_2, 0);
    if (compare < 0) {
      error = bitwise_subtraction(bigdec2, bigdec1, result, sign_res);
    } else {
      sign_res = 1;
      error = bitwise_subtraction(bigdec1, bigdec2, result, sign_res);
    }
  } else if (sign1 == 0 && sign2 == 1) {
    set_sign(&value_2, 0);
    error = s21_add(value_1, value_2, result);
  }
  return error;
}
