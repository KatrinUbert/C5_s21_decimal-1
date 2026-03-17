#include "s21_decimal.h"

/*add and mul*/

void s21_zeroing(s21_decimal* result) {
  for (int i = 0; i < 4; i++) {
    result->bits[i] = 0;
  }
}

void s21_big_zeroing(s21_big_decimal* result) {
  for (int i = 0; i < 8; i++) {
    result->bits[i] = 0;
  }
}

int s21_dec_to_big_dec(s21_decimal dec, s21_big_decimal* bigdec) {
  for (int i = 0; i < 3; i++) {
    bigdec->bits[i] = dec.bits[i];
  }
  bigdec->bits[7] = dec.bits[3];

  return 0;
}

void s21_big_dec_to_dec(s21_decimal* dec, s21_big_decimal bigdec, int exp,
                        int sign) {
  dec->bits[0] = bigdec.bits[0];
  dec->bits[1] = bigdec.bits[1];
  dec->bits[2] = bigdec.bits[2];
  dec->bits[3] = exp << 16;
  if (sign) {
    s21_set_sign(dec);
  }
}

void s21_decr_mantissa(s21_big_decimal* tmp_res, int* exp) {
  int remainder = 0;
  int sum_rem = 0;
  while (*exp > 0 && (tmp_res->bits[3] != 0 || tmp_res->bits[4] != 0 ||
                      tmp_res->bits[5] != 0 || tmp_res->bits[6] != 0)) {
    remainder = s21_div_10(tmp_res);
    sum_rem += remainder;
    (*exp)--;
  }

  while (*exp > 28) {
    remainder = s21_div_10(tmp_res);
    sum_rem += remainder;
    (*exp)--;
  }
  rounding(tmp_res, remainder, sum_rem);
}

int s21_check_overflow(s21_big_decimal* big, int sign) {
  int ret = 0;
  for (int i = 3; i < 7; i++) {
    if (big->bits[i] != 0) {
      ret = (sign) ? 2 : 1;
    }
  }
  return ret;
}

int s21_div_10(s21_big_decimal* big_dec) {
  unsigned long long remainder = 0;
  for (int i = 6; i >= 0; i--) {
    unsigned long long value = (remainder << 32) | big_dec->bits[i];
    big_dec->bits[i] = value / 10;
    remainder = value % 10;
  }
  return (int)remainder;
}

void rounding(s21_big_decimal* big_dec, int remainder, int sum_rem) {
  if (remainder > 5) {
    s21_big_decimal one = {.bits = {1}};
    s21_add_num(*big_dec, one, big_dec);
  } else if (remainder == 5) {
    int odd = 0;
    if ((big_dec->bits[0] % 2 != 0) || ((sum_rem - 5) > 0)) {
      odd = 1;
    }
    if (odd) {
      s21_big_decimal one = {.bits = {1}};
      s21_add_num(*big_dec, one, big_dec);
    }
  }
}

void s21_add_num(s21_big_decimal val_1, s21_big_decimal val_2,
                 s21_big_decimal* tmp_res) {
  s21_big_zeroing(tmp_res);

  int mind = 0;
  for (int i = 0; i < 256; i++) {
    int bit1 = get_bit_big(val_1, i);
    int bit2 = get_bit_big(val_2, i);
    int sum = bit1 + bit2 + mind;
    set_bit_big(tmp_res, i, sum % 2);
    mind = sum / 2;
  }
}

int s21_check_zero(s21_decimal dec) {
  int ret = (!dec.bits[0] && !dec.bits[1] && !dec.bits[2]) ? 1 : 0;
  return ret;
}

void s21_shift_left_on_num(s21_big_decimal* dec_1, s21_big_decimal dec_2,
                           int n) {
  for (int i = 0; i + n < 224; i++) {
    if (s21_bigdecimal_get_bit(dec_2, i) & 1) {
      dec_1->bits[(i + n) / 32] |= 1 << (i + n) % 32;
    }
  }
}

/*sub and div*/

int compare_numbers_big(s21_big_decimal value_1, s21_big_decimal value_2) {
  int f = 0;
  for (int i = 7; i >= 0; i--) {
    if (value_1.bits[i] != value_2.bits[i] && f == 0) {
      if (value_1.bits[i] > value_2.bits[i]) {
        f = 1;
      } else {
        f = -1;
      }
    }
  }
  return f;
}

void set_scale_big(s21_big_decimal* value, int scale) {
  value->bits[7] = (value->bits[7] & 0xFF00FFFF) | (scale << 16);
}

int what_order_big(s21_big_decimal number) {
  return ((number.bits[7] & ORDER) >> 16);
}

int get_bit(s21_decimal value, int pos) {
  int res = -1;
  if (pos >= 0 && pos < 96) {
    int index = pos / 32;
    int bit_pos = pos % 32;
    int mask = (1 << bit_pos);
    res = ((value.bits[index] & mask) != 0);
  }
  return res;
}

int get_bit_big(s21_big_decimal value, int pos) {
  int res = -1;
  if (pos >= 0 && pos < 224) {
    int index = pos / 32;
    int bit_pos = pos % 32;
    int mask = (1 << bit_pos);
    res = ((value.bits[index] & mask) != 0);
  }
  return res;
}

int set_bit(s21_decimal* value, int pos, unsigned num) {
  int res = -1;
  if (pos >= 0 && pos < 128) {
    int mask = 0;
    int index = pos / 32;
    int bit_pos = pos % 32;
    if (num == 1) {
      mask = (1 << bit_pos);
      value->bits[index] |= mask;
    } else if (num == 0) {
      mask = ~(1 << bit_pos);
      value->bits[index] &= mask;
    }
    res = (value->bits[index] & mask) != 0;
  }
  return res;
}

int set_bit_big(s21_big_decimal* value, int pos, unsigned num) {
  int res = -1;
  if (pos >= 0 && pos < 256) {
    int mask = 0;
    int index = pos / 32;
    int bit_pos = pos % 32;
    if (num == 1) {
      mask = (1 << bit_pos);
      value->bits[index] |= mask;
    } else if (num == 0) {
      mask = ~(1 << bit_pos);
      value->bits[index] &= mask;
    }
    res = (value->bits[index] & mask) != 0;
  }
  return res;
}

void bitwise_addition(s21_big_decimal value1, s21_big_decimal value2,
                      s21_big_decimal* result) {
  unsigned memory = 0;
  for (int i = 0; i < 32 * 7; ++i) {
    unsigned result_bit =
        get_bit_big(value1, i) + get_bit_big(value2, i) + memory;
    memory = result_bit / 2;
    result_bit %= 2;
    set_bit_big(result, i, result_bit);
  }
}

void shift_left(s21_big_decimal* value, int shift) {
  unsigned memory = 0;
  for (int i = 0; i < 7; ++i) {
    unsigned temp = value->bits[i];
    value->bits[i] <<= shift;
    value->bits[i] |= memory;
    memory = temp >> (32 - shift);
  }
}

void shift_right(s21_big_decimal* value, int shift) {
  unsigned memory = 0;
  for (int i = 6; i >= 0; --i) {
    unsigned temp = value->bits[i];
    value->bits[i] >>= shift;
    value->bits[i] |= memory;
    memory = temp << (32 - shift);
  }
}

int scale_comparison(s21_big_decimal value1, s21_big_decimal value2) {
  int f = 0;
  int scale1 = s21_bigdecimal_get_scale(value1);
  int scale2 = s21_bigdecimal_get_scale(value2);
  if (scale1 > scale2)
    f = 1;
  else if (scale2 > scale1)
    f = 2;
  return f;
}

void multi_by_ten(s21_big_decimal* value) {
  s21_big_decimal temp = *value;
  shift_left(&temp, 1);
  shift_left(value, 3);
  bitwise_addition(*value, temp, value);
  int scale = s21_bigdecimal_get_scale(*value);
  scale += 1;
  value->bits[7] &= ~ORDER;
  value->bits[7] |= (scale << 16);
}

void normalize_decimals(s21_big_decimal* value1, s21_big_decimal* value2) {
  int scale_comparison_result = scale_comparison(*value1, *value2);
  while (scale_comparison_result != 0) {
    if (scale_comparison_result == 1) {
      multi_by_ten(value2);
    } else if (scale_comparison_result == 2) {
      multi_by_ten(value1);
    }
    scale_comparison_result = scale_comparison(*value1, *value2);
  }
}
int bitwise_subtraction(s21_big_decimal value1, s21_big_decimal value2,
                        s21_decimal* result, int sign) {
  int error = 0;
  s21_big_decimal res_big = {0};
  unsigned borrow = 0;
  for (int i = 0; i < 32 * 7; ++i) {
    int result_bit = get_bit_big(value1, i) - get_bit_big(value2, i) - borrow;
    if (result_bit < 0) {
      result_bit += 2;
      borrow = 1;
    } else
      borrow = 0;
    set_bit_big(&res_big, i, result_bit);
  }
  int exp = s21_bigdecimal_get_scale(value1);
  int exp_res_start = exp;
  s21_decr_mantissa(&res_big, &exp);
  error = s21_check_overflow(&res_big, sign);
  if (error == 0) {
    if ((res_big.bits[0] == 0) && (res_big.bits[1] == 0) &&
        (res_big.bits[2] == 0) && exp_res_start > 28) {
      error = 1;
      result->bits[3] = exp << 16;
    } else
      s21_big_dec_to_dec(result, res_big, exp, sign);
  }
  return error;
}

void check_zero(s21_big_decimal res_big, int* error) {
  if ((res_big.bits[0] == 0) && (res_big.bits[1] == 0) &&
      (res_big.bits[2] == 0)) {
    res_big.bits[3] = 0;
    *error = 2;
  }
}

void bitwise_sub(s21_big_decimal value1, s21_big_decimal value2,
                 s21_big_decimal* result) {
  unsigned borrow = 0;
  s21_big_zeroing(result);
  for (int i = 0; i < 32 * 7; ++i) {
    int result_bit = get_bit_big(value1, i) - get_bit_big(value2, i) - borrow;
    if (result_bit < 0) {
      result_bit += 2;
      borrow = 1;
    } else
      borrow = 0;
    set_bit_big(result, i, result_bit);
  }
}

void multi_by_ten_for_div(s21_big_decimal* value) {
  s21_big_decimal temp = *value;
  shift_left(&temp, 1);
  shift_left(value, 3);
  bitwise_addition(*value, temp, value);
}

void div_bitwise(s21_big_decimal* remains, s21_big_decimal value_2,
                 s21_big_decimal* res_big) {
  s21_big_zeroing(res_big);
  s21_big_decimal divider = value_2;
  int shifter = 0;
  while (compare_numbers_big(*remains, divider) >= 0) {
    shift_left(&divider, 1);
    shifter++;
  }
  for (int i = shifter - 1; i >= 0; i--) {
    shift_right(&divider, 1);
    if (compare_numbers_big(*remains, divider) >= 0) {
      bitwise_sub(*remains, divider, remains);
      set_bit_big(res_big, i, 1);
    } else {
      set_bit_big(res_big, i, 0);
    }
  }
}

int divs(s21_big_decimal value_1, s21_big_decimal value_2,
         s21_big_decimal* res_big) {
  s21_big_decimal remains = value_1;
  div_bitwise(&remains, value_2, res_big);
  int scale = 0;
  s21_big_decimal zero = {0};
  while (compare_numbers_big(remains, zero) != 0 && scale <= 28) {
    ++scale;
    multi_by_ten_for_div(&remains);
    multi_by_ten_for_div(res_big);
    s21_big_decimal digit = {0};
    div_bitwise(&remains, value_2, &digit);
    bitwise_addition(*res_big, digit, res_big);
  }
  return scale;
}
