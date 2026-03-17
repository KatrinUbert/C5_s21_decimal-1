#include "s21_decimal.h"

int s21_truncate(s21_decimal number, s21_decimal *result) {
  if (result == NULL) return 1;
  int flag = 0;
  int scale = s21_get_scale(number);
  int sign = s21_get_sign(number);
  if (scale > 28) {
    flag = 1;
  }
  *result = number;
  if (scale > 0) {
    for (int i = 0; i < scale; i++) {
      div_ten(result, 1);
    }
    s21_set_scale(result, 0);
  }
  if (sign == 1) s21_set_sign_truncate(result);
  return flag;
}

int s21_round(s21_decimal number, s21_decimal *result) {
  if (result == NULL) return 1;
  int flag = 0;
  int scale = s21_get_scale(number);
  int sign = s21_get_sign(number);
  s21_decimal temp = number;
  s21_zeroing(result);

  if (scale > 28) flag = 1;

  int ost = s21_remainder(temp, scale);
  s21_truncate(number, result);

  if (scale > 0) {
    s21_decimal one = {{1, 0, 0, 0}};
    s21_decimal two = {{1, 0, 0, 0}};
    s21_set_sign(&two);
    if (ost >= 5) {
      if (sign == 1) {
        add(*result, two, result);
      } else {
        add(*result, one, result);
      }
    } else {
    }
  }

  s21_set_scale(result, 0);
  if (sign == 1) s21_set_sign_truncate(result);

  return flag;
}

int s21_floor(s21_decimal number, s21_decimal *result) {
  if (result == NULL) return 1;
  int flag = 0;
  int sign = s21_get_sign(number);
  int scale = s21_get_scale(number);
  s21_zeroing(result);
  s21_decimal temp = number;
  int ost = s21_remainder(temp, scale);
  s21_truncate(number, result);
  if (scale > 28) {
    flag = 1;
  }
  if (scale > 0 && ost > 0 && sign == 1) {
    s21_decimal one;
    one.bits[0] = 1;
    one.bits[1] = 0;
    one.bits[2] = 0;
    one.bits[3] = 0;
    add(*result, one, result);
  }
  s21_set_scale(result, 0);
  if (sign == 1) s21_set_sign_truncate(result);
  return flag;
}

int s21_negate(s21_decimal number, s21_decimal *result) {
  if (result == NULL) return 1;
  s21_decimal one = {{1, 0, 0, 0}};
  s21_set_sign(&one);
  s21_mul(number, one, result);
  return 0;
}
