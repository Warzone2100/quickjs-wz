/*
 * detmath: math functions with the same results on every platform
 *
 * Copyright (c) 2026 Warzone 2100 Project
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
// See README.md

#ifndef __INCLUDED_DETMATH_DETMATH_H__
#define __INCLUDED_DETMATH_DETMATH_H__

#ifdef __cplusplus
extern "C" {
#endif

double detmath_acos(double x);
double detmath_acosh(double x);
double detmath_asin(double x);
double detmath_asinh(double x);
double detmath_atan(double x);
double detmath_atan2(double y, double x);
double detmath_atanh(double x);
double detmath_cbrt(double x);
double detmath_cos(double x);
double detmath_cosh(double x);
double detmath_exp(double x);
double detmath_expm1(double x);
double detmath_hypot(double x, double y);
double detmath_log(double x);
double detmath_log10(double x);
double detmath_log1p(double x);
double detmath_log2(double x);
double detmath_pow(double x, double y);
double detmath_sin(double x);
double detmath_sinh(double x);
double detmath_tan(double x);
double detmath_tanh(double x);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // __INCLUDED_DETMATH_DETMATH_H__
