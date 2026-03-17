#include "s21_decimal.h"

int is_correct_s21_decimal(s21_decimal value) {
  int result = OK;
  if (((value.bits[3] & BITS) != 0) || (s21_get_scale(value) > 28)) {
    result = CONVERSION_ERROR;
  }
  return result;
}

void s21_parse_float(float src, uint64_t *int_part, int *scale) {
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%.6e", src);

  char *e_pos = strchr(buffer, 'e');
  char mantissa[16] = {0};
  int mantissa_len = 0;

  for (char *p = buffer; p < e_pos; p++) {
    if (*p >= '0' && *p <= '9') {
      mantissa[mantissa_len++] = *p;
    }
  }

  *int_part = strtoull(mantissa, NULL, 10);
  int exponent = atoi(e_pos + 1);
  *scale = 6 - exponent;

  while (*scale > 0 && *int_part % 10 == 0) {
    *int_part /= 10;
    (*scale)--;
  }
}
