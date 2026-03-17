#include "s21_decimal.h"

int s21_get_bit(s21_decimal number, int pozition_bit) {
  unsigned int res = 1;
  unsigned int poz = pozition_bit / 32;
  res <<= pozition_bit % 32;
  res = (number.bits[poz] & res) ? 1 : 0;
  return res;
}

int s21_bigdecimal_get_bit(s21_big_decimal bignumber, int pozition_bit) {
  unsigned int res = 1;
  unsigned int poz = pozition_bit / 32;
  res <<= pozition_bit % 32;
  res = (bignumber.bits[poz] & res) ? 1 : 0;
  return res;
}

int s21_get_scale(s21_decimal number) {
  return ((number.bits[3] & ORDER) >> 16);
}

int s21_bigdecimal_get_scale(s21_big_decimal bignumber) {
  return ((bignumber.bits[7] & ORDER) >> 16);
}

int s21_get_sign(s21_decimal number) {
  int sign1 = 0;
  sign1 = (number.bits[3] & SIGN) ? 1 : 0;
  return sign1;
}

void s21_set_sign(s21_decimal* number) {
  if (number == NULL) return;
  if ((s21_get_sign(*number)) == 0) {
    number->bits[3] |= SIGN;
  } else {
    number->bits[3] &= ~SIGN;
  }
}

void set_sign(s21_decimal* value, int sign) { set_bit(value, 127, sign); }

void div_ten(s21_decimal* number, int scale) {
  unsigned long long remainder = 0;
  for (int j = 0; j < scale; j++) {
    for (int i = 2; i >= 0; i--) {
      unsigned long long value = (remainder << 32) | number->bits[i];
      number->bits[i] = value / 10;
      remainder = value % 10;
    }
  }
}

void s21_set_scale(s21_decimal* number, int scale) {
  if (number == NULL) return;
  int binary[8] = {0};
  int binary2[8] = {0};
  int i = 0;
  number->bits[3] &= ~ORDER;
  while (scale > 0 && i < 8) {
    binary[i] = scale % 2;
    scale = scale / 2;
    i++;
  }
  for (int j = 0; j < 8; j++) {
    binary2[j] = binary[7 - j];
    number->bits[3] |= (binary2[j] << (23 - j));
  }
}

void s21_set_sign_truncate(s21_decimal* number) {
  number->bits[3] |= 0x80000000;
}

int s21_remainder(s21_decimal number, int scale) {
  unsigned long long remainder = 0;
  s21_decimal temp = number;
  for (int j = 0; j < scale; j++) {
    remainder = 0;
    for (int i = 2; i >= 0; i--) {
      unsigned long long value = (remainder << 32) | temp.bits[i];
      temp.bits[i] = value / 10;
      remainder = value % 10;
    }
  }
  return remainder;
}

void add(s21_decimal temp1, s21_decimal temp2, s21_decimal* result) {
  s21_zeroing(result);
  int prev_ch = 0, cur_ch = 0;
  for (int i = 0; i < 96; i++) {
    int x = ((temp1.bits[i / 32] >> (i % 32)) & 1);
    int y = ((temp2.bits[i / 32] >> (i % 32)) & 1);
    cur_ch = x ^ y ^ prev_ch;

    result->bits[i / 32] |= (cur_ch << (i % 32));
    prev_ch = (x + y + prev_ch > 1) ? 1 : 0;
  }
}
