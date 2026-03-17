#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int result = OK;
  if (dst != NULL) {
    for (int i = 0; i < 4; i++) dst->bits[i] = 0;
    if (src < 0) {
      src *= -1;
      s21_set_sign(dst);
    }
    dst->bits[0] = src;
  } else {
    result = CONVERSION_ERROR;
  }
  return result;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int result = OK;

  if (dst == NULL) result = CONVERSION_ERROR;
  if (result == OK && (isnan(src) || isinf(src))) result = CONVERSION_ERROR;
  if (result == OK) s21_zeroing(dst);

  int sign = 0;
  if (result == OK && src < 0) {
    sign = 1;
    src = -src;
  }

  if (result == OK && (src > MAX_DECIMAL || (src != 0 && src < MIN_DECIMAL)))
    result = CONVERSION_ERROR;

  if (result == OK) {
    uint64_t int_part = 0;
    int scale = 0;
    s21_parse_float(src, &int_part, &scale);

    if (int_part > MAX_DECIMAL) {
      result = CONVERSION_ERROR;
    } else {
      dst->bits[0] = (uint32_t)(int_part & 0xFFFFFFFF);
      dst->bits[1] = (uint32_t)((int_part >> 32) & 0xFFFFFFFF);
      dst->bits[2] = 0;
      dst->bits[3] = (scale << 16);
      if (sign) dst->bits[3] |= SIGN_MASK;
    }
  }

  return result;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int result = OK;
  s21_decimal truncated = {0};

  if (dst == NULL || is_correct_s21_decimal(src) != OK) {
    result = CONVERSION_ERROR;
  } else if (s21_truncate(src, &truncated) != OK) {
    result = CONVERSION_ERROR;
  } else {
    int sign = s21_get_sign(truncated);

    if (truncated.bits[1] != 0 || truncated.bits[2] != 0 ||
        (!sign && truncated.bits[0] > INT_MAX) ||
        (sign && truncated.bits[0] > (uint32_t)INT_MAX + 1)) {
      result = CONVERSION_ERROR;
    } else {
      *dst = (int)truncated.bits[0];
      if (sign) {
        *dst = -(*dst);
      }
    }
  }

  return result;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int result = OK;
  if (dst == NULL || is_correct_s21_decimal(src)) {
    if (dst != NULL) {
      *dst = (float)0;
    }
    result = CONVERSION_ERROR;
  }
  if (!result) {
    int sign = s21_get_sign(src);
    int scale = s21_get_scale(src);
    double temp = src.bits[0];
    for (int i = 1; i < 3; i++) {
      temp += (double)src.bits[i] * pow(2.0, 32.0 * i);
    }
    for (int i = 0; i < scale; i++) {
      temp /= 10.0;
    }
    if (sign) temp = -temp;
    *dst = (float)temp;
  }
  return result;
}