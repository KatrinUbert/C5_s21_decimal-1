#include "s21_decimal.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int error = 0;
  if (value_2.bits[0] == 0 && value_2.bits[1] == 0 && value_2.bits[2] == 0)
    error = 3;
  else {
    int sign1 = s21_get_sign(value_1);
    int sign2 = s21_get_sign(value_2);
    int sign = 0;
    s21_zeroing(result);
    s21_big_decimal bigdec1 = {0};
    s21_big_decimal bigdec2 = {0};
    s21_big_decimal res_big = {0};
    s21_dec_to_big_dec(value_1, &bigdec1);
    s21_dec_to_big_dec(value_2, &bigdec2);
    normalize_decimals(&bigdec1, &bigdec2);
    bigdec1.bits[7] = 0;
    bigdec2.bits[7] = 0;
    int scale = divs(bigdec1, bigdec2, &res_big);
    set_scale_big(&res_big, scale);
    int exp = s21_bigdecimal_get_scale(res_big);
    int exp_res_start = exp;
    s21_decr_mantissa(&res_big, &exp);
    if (sign1 != sign2) sign = 1;
    error = s21_check_overflow(&res_big, sign);
    if (error == 0) {
      if ((res_big.bits[0] == 0) && (res_big.bits[1] == 0) &&
          (res_big.bits[2] == 0) && exp_res_start > 28) {
        error = 1;
        res_big.bits[3] = exp << 16;
      } else {
        s21_big_dec_to_dec(result, res_big, exp, sign);
        check_zero(res_big, &error);
      }
    }
  }
  return error;
}
