#include "s21_decimal.h"

int s21_mul(s21_decimal val_1, s21_decimal val_2, s21_decimal *res) {
  int error = 0;
  s21_zeroing(res);

  if (s21_check_zero(val_1) || s21_check_zero(val_2)) {
    error = 0;
  } else {
    int sign_res = (s21_get_sign(val_1) != s21_get_sign(val_2));
    int exp_res = s21_get_scale(val_1) + s21_get_scale(val_2);
    int exp_res_start = exp_res;

    s21_big_decimal big_val_1 = {0};
    s21_big_decimal big_val_2 = {0};
    s21_big_decimal tmp_res = {0};
    s21_dec_to_big_dec(val_1, &big_val_1);

    for (int i = 0; i < 96; i++) {
      if (s21_get_bit(val_2, i) & 1) {
        s21_big_zeroing(&big_val_2);
        s21_shift_left_on_num(&big_val_2, big_val_1, i);
        s21_add_num(tmp_res, big_val_2, &tmp_res);
      }
    }

    s21_decr_mantissa(&tmp_res, &exp_res);

    error = s21_check_overflow(&tmp_res, sign_res);

    if (error == 0) {
      if ((tmp_res.bits[0] == 0) && (tmp_res.bits[1] == 0) &&
          (tmp_res.bits[2] == 0) && exp_res_start > 28) {
        error = 1;
        res->bits[3] = exp_res << 16;
      } else {
        s21_big_dec_to_dec(res, tmp_res, exp_res, sign_res);
      }
    }
  }
  return error;
}
