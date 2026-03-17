#include "s21_decimal.h"

int s21_is_equal(s21_decimal value1, s21_decimal value2) {
  int result = 0;

  if (s21_check_zero(value1) && s21_check_zero(value2)) {
    result = 1;
  } else if (s21_get_sign(value1) != s21_get_sign(value2)) {
    result = 0;
  } else {
    s21_decimal v1 = value1;
    s21_decimal v2 = value2;

    if (s21_align_scales_for_comparison(&v1, &v2) == 0) {
      unsigned int m1[3], m2[3];
      s21_get_mantissa(v1, m1);
      s21_get_mantissa(v2, m2);
      result = (s21_compare_mantissas(m1, m2) == 0) ? 1 : 0;
    }
  }

  return result;
}

int s21_is_not_equal(s21_decimal value1, s21_decimal value2) {
  int result = 0;
  result = !s21_is_equal(value1, value2);
  return result;
}

int s21_is_less(s21_decimal value1, s21_decimal value2) {
  int result = 0;

  if (!(s21_check_zero(value1) && s21_check_zero(value2))) {
    int sign1 = s21_get_sign(value1);
    int sign2 = s21_get_sign(value2);

    if (sign1 != sign2) {
      result = sign1 && !sign2 ? 1 : 0;
    } else {
      s21_decimal v1 = value1, v2 = value2;
      int align_error = s21_align_scales_for_comparison(&v1, &v2);

      if (align_error) {
        int scale1 = s21_get_scale(value1);
        int scale2 = s21_get_scale(value2);
        result = ((scale1 > scale2) ^ sign1) ? 1 : 0;
      } else {
        unsigned int mantissa1[3], mantissa2[3];
        s21_get_mantissa(v1, mantissa1);
        s21_get_mantissa(v2, mantissa2);

        for (int i = 2; i >= 0 && result == 0; i--) {
          if (mantissa1[i] != mantissa2[i]) {
            result = ((mantissa1[i] < mantissa2[i]) ^ sign1) ? 1 : 0;
          }
        }
      }
    }
  }
  return result;
}

int s21_is_less_or_equal(s21_decimal value1, s21_decimal value2) {
  int result = 0;
  if (s21_is_less(value1, value2) || s21_is_equal(value1, value2)) {
    result = 1;
  }
  return result;
}

int s21_is_greater(s21_decimal value1, s21_decimal value2) {
  int result = 0;
  if (!s21_is_less_or_equal(value1, value2)) {
    result = 1;
  }
  return result;
}

int s21_is_greater_or_equal(s21_decimal value1, s21_decimal value2) {
  int result = 0;
  if (!s21_is_less(value1, value2)) {
    result = 1;
  }
  return result;
}
