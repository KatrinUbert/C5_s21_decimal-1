#include "s21_decimal.h"

int s21_align_scales_for_comparison(s21_decimal *value1, s21_decimal *value2) {
  int result = 0;
  int i = 0;

  if (!value1 || !value2) {
    result = 1;
  } else {
    int scale1 = s21_get_scale(*value1);
    int scale2 = s21_get_scale(*value2);

    if (scale1 == scale2) {
      result = 0;
    } else if (scale1 > 28 || scale2 > 28) {
      result = 1;
    } else {
      s21_decimal *less_scale = scale1 < scale2 ? value1 : value2;
      int steps = abs(scale1 - scale2);

      while ((result == 0) && (i < steps)) {
        unsigned int temp[3] = {0};
        if (s21_multiply_mantissa_by_10(less_scale->bits, temp)) {
          result = 1;
        } else {
          memcpy(less_scale->bits, temp, sizeof(temp));
          s21_set_scale(less_scale, s21_get_scale(*less_scale) + 1);
        }
        i++;
      }
    }
  }

  return result;
}

void s21_get_mantissa(s21_decimal value, unsigned int *mantissa) {
  if (mantissa) {
    mantissa[0] = value.bits[0];
    mantissa[1] = value.bits[1];
    mantissa[2] = value.bits[2];
  }
}

int s21_multiply_mantissa_by_10(unsigned int *mantissa, unsigned int *result) {
  int is_carry = 0;
  if (mantissa && result) {
    unsigned long long carry = 0;
    for (int i = 0; i < 3; i++) {
      unsigned long long product = (unsigned long long)mantissa[i] * 10 + carry;
      result[i] = (unsigned int)(product & 0xFFFFFFFFu);
      carry = product >> 32;
    }
    if (carry != 0) {
      is_carry = 1;
    }
  }
  return is_carry;
}

int s21_compare_mantissas(unsigned int *mantissa1, unsigned int *mantissa2) {
  int result = 0;
  if (mantissa1 && mantissa2) {
    int i = 2;
    while (i >= 0 && result == 0) {
      if (mantissa1[i] > mantissa2[i]) {
        result = 1;
      } else if (mantissa1[i] < mantissa2[i]) {
        result = -1;
      }
      i--;
    }
  }
  return result;
}
