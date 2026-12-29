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
#include "detmath.h"

#include "src/base/ieee754.h"
#include "src/base/build_config.h"

#include <cmath>
#include <limits>
#include <utility>

namespace ieee754 = v8::base::ieee754;

double detmath_acos(double x) { return ieee754::acos(x); }
double detmath_acosh(double x) { return ieee754::acosh(x); }
double detmath_asin(double x) { return ieee754::asin(x); }
double detmath_asinh(double x) { return ieee754::asinh(x); }
double detmath_atan(double x) { return ieee754::atan(x); }
double detmath_atan2(double y, double x) { return ieee754::atan2(y, x); }
double detmath_atanh(double x) { return ieee754::atanh(x); }
double detmath_cbrt(double x) { return ieee754::cbrt(x); }
double detmath_cos(double x) { return ieee754::cos(x); }
double detmath_cosh(double x) { return ieee754::cosh(x); }
double detmath_exp(double x) { return ieee754::exp(x); }
double detmath_expm1(double x) { return ieee754::expm1(x); }
double detmath_log(double x) { return ieee754::log(x); }
double detmath_log10(double x) { return ieee754::log10(x); }
double detmath_log1p(double x) { return ieee754::log1p(x); }
double detmath_log2(double x) { return ieee754::log2(x); }
double detmath_pow(double x, double y) { return ieee754::pow(x, y); }
double detmath_sin(double x) { return ieee754::sin(x); }
double detmath_sinh(double x) { return ieee754::sinh(x); }
double detmath_tan(double x) { return ieee754::tan(x); }
double detmath_tanh(double x) { return ieee754::tanh(x); }

// V8 has no hypot(). This only uses operations that are correctly rounded.
double detmath_hypot(double x, double y)
{
	double a = std::fabs(x);
	double b = std::fabs(y);
	if (std::isinf(a) || std::isinf(b))
	{
		return std::numeric_limits<double>::infinity(); // even if the other is NaN
	}
	if (std::isnan(a) || std::isnan(b))
	{
		return std::numeric_limits<double>::quiet_NaN();
	}
	if (a < b)
	{
		std::swap(a, b);
	}
	if (b <= a * 0x1p-60)
	{
		return a; // b is too small to matter
	}
	// Scale by a power of 2, so the squares don't overflow or underflow
	double unscale = 1.;
	if (a > 0x1p+500)
	{
		a *= 0x1p-600;
		b *= 0x1p-600;
		unscale = 0x1p+600;
	}
	else if (b < 0x1p-450)
	{
		a *= 0x1p+600;
		b *= 0x1p+600;
		unscale = 0x1p-600;
	}
	return std::sqrt(a * a + b * b) * unscale;
}
