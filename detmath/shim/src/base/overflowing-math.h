/*
 * detmath: replacement for a V8 header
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
#ifndef __INCLUDED_DETMATH_SHIM_OVERFLOWING_MATH_H__
#define __INCLUDED_DETMATH_SHIM_OVERFLOWING_MATH_H__

#include <cmath>
#include <cstdint>
#include <limits>

namespace v8 {
namespace base {

inline int32_t SubWithWraparound(int32_t a, int32_t b)
{
	return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
}

template <typename T>
inline T NegateWithWraparound(T a)
{
	return (a == std::numeric_limits<T>::min()) ? a : -a;
}

/// x / y, without the undefined behavior of a division by 0
inline double Divide(double x, double y)
{
	if (y != 0)
	{
		return x / y;
	}
	if (x == 0 || x != x)
	{
		return std::numeric_limits<double>::quiet_NaN();
	}
	const bool negative = std::signbit(x) != std::signbit(y);
	return negative ? -std::numeric_limits<double>::infinity() : std::numeric_limits<double>::infinity();
}

} // namespace base
} // namespace v8

#endif // __INCLUDED_DETMATH_SHIM_OVERFLOWING_MATH_H__
