#include "s21_decimal.h"

int s21_add(s21_decimal val_1, s21_decimal val_2, s21_decimal *res) {
  int error = 0, sign_res = 0;
  s21_zeroing(res);
  int sign_1 = s21_get_sign(val_1);
  int sign_2 = s21_get_sign(val_2);
  if (sign_1 == sign_2) {
    s21_big_decimal big_val_1 = {0};
    s21_big_decimal big_val_2 = {0};
    s21_big_decimal tmp_res = {0};
    s21_dec_to_big_dec(val_1, &big_val_1);
    s21_dec_to_big_dec(val_2, &big_val_2);
    normalize_decimals(&big_val_1, &big_val_2);
    int exp_1 = what_order_big(big_val_1);
    int exp_res_start = exp_1;
    s21_add_num(big_val_1, big_val_2, &tmp_res);
    s21_decr_mantissa(&tmp_res, &exp_1);
    error = s21_check_overflow(&tmp_res, sign_1);
    sign_res = (sign_1 == 0) ? 0 : 1;
    if (error == 0) {
      if ((tmp_res.bits[0] == 0) && (tmp_res.bits[1] == 0) &&
          (tmp_res.bits[2] == 0) && exp_res_start > 28) {
        error = 1;
        res->bits[3] = exp_1 << 16;
      } else {
        s21_big_dec_to_dec(res, tmp_res, exp_1, sign_res);
      }
    }
  } else {
    if (sign_1) {
      s21_set_sign(&val_1);
      error = s21_sub(val_1, val_2, res);
      s21_set_sign(res);
    } else {
      s21_set_sign(&val_2);
      error = s21_sub(val_1, val_2, res);
    }
  }
  return error;
}
