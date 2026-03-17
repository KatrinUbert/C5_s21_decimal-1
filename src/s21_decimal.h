#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECIMAL
#define SIGN 0x80000000
#define ORDER 0x00FF0000
#define BITS 0x7F00FFFF
#define SHIFT 0x80000000
#define MAX_DECIMAL 79228162514264337593543950335.0f
#define MIN_DECIMAL 1e-28f
#define SIGN_MASK (1u << 31)

enum NAME_CONSTANT { OK, CONVERSION_ERROR };

typedef struct {
  unsigned int bits[4];
} s21_decimal;

typedef struct {
  unsigned int bits[8];
} s21_big_decimal;

/* add and mul */
int s21_add(s21_decimal val_1, s21_decimal val_2, s21_decimal* res);
int s21_mul(s21_decimal val_1, s21_decimal val_2, s21_decimal* res);

void s21_zeroing(s21_decimal* result);
void s21_big_zeroing(s21_big_decimal* result);
int s21_dec_to_big_dec(s21_decimal dec, s21_big_decimal* bigdec);
void s21_big_dec_to_dec(s21_decimal* dec, s21_big_decimal bigdec, int exp,
                        int sign);
void s21_decr_mantissa(s21_big_decimal* tmp_res, int* exp);
int s21_check_overflow(s21_big_decimal* big, int sign);
int s21_div_10(s21_big_decimal* big_dec);
void rounding(s21_big_decimal* big_dec, int remainder, int sum_rem);
void s21_add_num(s21_big_decimal val_1, s21_big_decimal val_2,
                 s21_big_decimal* tmp_res);
int s21_check_zero(s21_decimal dec);
void s21_shift_left_on_num(s21_big_decimal* dec_1, s21_big_decimal dec_2,
                           int n);
int what_order_big(s21_big_decimal number);

/*sub and div*/
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);

int get_bit(s21_decimal value, int pos);
int get_bit_big(s21_big_decimal value, int pos);
int set_bit(s21_decimal* value, int pos, unsigned num);
int set_bit_big(s21_big_decimal* value, int pos, unsigned num);
void bitwise_addition(s21_big_decimal value1, s21_big_decimal value2,
                      s21_big_decimal* result);
void shift_left(s21_big_decimal* value, int shift);
void shift_right(s21_big_decimal* value, int shift);
int scale_comparison(s21_big_decimal value1, s21_big_decimal value2);
void multi_by_ten(s21_big_decimal* value);
void normalize_decimals(s21_big_decimal* value1, s21_big_decimal* value2);
int bitwise_subtraction(s21_big_decimal value1, s21_big_decimal value2,
                        s21_decimal* result, int sign);
void check_zero(s21_big_decimal res_big, int* error);
void bitwise_sub(s21_big_decimal value1, s21_big_decimal value2,
                 s21_big_decimal* result);
void multi_by_ten_for_div(s21_big_decimal* value);
void div_bitwise(s21_big_decimal* remains, s21_big_decimal value_2,
                 s21_big_decimal* res_big);
int divs(s21_big_decimal value_1, s21_big_decimal value_2,
         s21_big_decimal* res_big);
void set_scale_big(s21_big_decimal* value, int scale);
int compare_numbers_big(s21_big_decimal value_1, s21_big_decimal value_2);

/*other*/
int s21_truncate(s21_decimal number, s21_decimal* result);
int s21_round(s21_decimal number, s21_decimal* result);
int s21_floor(s21_decimal number, s21_decimal* result);
int s21_negate(s21_decimal number, s21_decimal* result);

int s21_get_bit(s21_decimal number, int pozition_bit);
int s21_bigdecimal_get_bit(s21_big_decimal bignumber, int pozition_bit);
int s21_get_scale(s21_decimal number);
int s21_bigdecimal_get_scale(s21_big_decimal bignumber);
int s21_get_sign(s21_decimal number);
void s21_set_sign(s21_decimal* number);
void set_sign(s21_decimal* value, int sign);
void div_ten(s21_decimal* number, int scale);
void s21_set_scale(s21_decimal* number, int scale);
void s21_set_sign_truncate(s21_decimal* number);
int s21_remainder(s21_decimal number, int scale);
void add(s21_decimal temp1, s21_decimal temp2, s21_decimal* result);

/*convertors and parsers*/
int is_correct_s21_decimal(s21_decimal value);
void s21_parse_float(float src, uint64_t* int_part, int* scale);

int s21_from_int_to_decimal(int src, s21_decimal* dst);
int s21_from_float_to_decimal(float src, s21_decimal* dst);
int s21_from_decimal_to_int(s21_decimal src, int* dst);
int s21_from_decimal_to_float(s21_decimal src, float* dst);

/*comparison*/
int s21_is_equal(s21_decimal value1, s21_decimal value2);
int s21_is_not_equal(s21_decimal value1, s21_decimal value2);
int s21_is_less(s21_decimal value1, s21_decimal value2);
int s21_is_greater(s21_decimal value1, s21_decimal value2);
int s21_is_less_or_equal(s21_decimal value1, s21_decimal value2);
int s21_is_greater_or_equal(s21_decimal value1, s21_decimal value2);

int s21_align_scales_for_comparison(s21_decimal* value1, s21_decimal* value2);
void s21_get_mantissa(s21_decimal value, unsigned int* mantissa);
int s21_multiply_mantissa_by_10(unsigned int* mantissa, unsigned int* result);
int s21_compare_mantissas(unsigned int* mantissa1, unsigned int* mantissa2);

#endif