#ifndef TESTS_H
#define TESTS_H

#define TOO_LARGE 1
#define TOO_LEAST 2
#define ARITHMETIC_CALCULATION_OK 0
#define DIV_BY_ZERO 3
#define SCALE_1 0x10000
#define SCALE_3 0x30000
#define MINUS_SIGN 0x80000000
#define SCALE_1_MINUS_SIGN 0x80010000
#define SCALE_3_MINUS_SIGN 0x80030000
#define SCALE_20_MINUS_SIGN 0x80140000
#define U_DECIMAL(v0, v1, v2, v3)                                 \
  {                                                               \
    {                                                             \
      (unsigned int)(v0), (unsigned int)(v1), (unsigned int)(v2), \
          (unsigned int)(v3)                                      \
    }                                                             \
  }
#define U_DECIMAL_SIGN(v0, v1, v2, sign) \
  U_DECIMAL(v0, v1, v2, ((unsigned int)(sign & 1) << 31))
#define U_DECIMAL_SCALE(v0, v1, v2, scale) \
  U_DECIMAL(v0, v1, v2, ((unsigned int)(scale & 0xFF) << 16))

#include <check.h>
#include <limits.h>
#include <locale.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_decimal.h"

Suite *add_suite(void);
Suite *sub_suite(void);
Suite *mul_suite(void);
Suite *div_suite(void);

Suite *s21_from_decimal_to_float_suite(void);
Suite *s21_from_decimal_to_int_suite(void);
Suite *s21_from_float_to_decimal_suite(void);
Suite *s21_from_int_to_decimal_suite(void);

Suite *decimal_comparison_suite(void);

Suite *floor_suite(void);
Suite *negate_suite(void);
Suite *round_suite(void);
Suite *truncate_suite(void);

void test_add(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_add_fail(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_mul(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_mul_fail(s21_decimal decimal1, s21_decimal decimal2, int code_check);

void test_div(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_div_fail(s21_decimal decimal1, s21_decimal decimal2, int code_check);

void test_sub(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_sub_fail(s21_decimal decimal1, s21_decimal decimal2, int check);

#endif