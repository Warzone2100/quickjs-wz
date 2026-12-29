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
#ifndef __INCLUDED_DETMATH_SHIM_BUILD_CONFIG_H__
#define __INCLUDED_DETMATH_SHIM_BUILD_CONFIG_H__

#if defined(__FAST_MATH__) || defined(_M_FP_FAST)
# error detmath must not be compiled with -ffast-math or /fp:fast
#endif

// Fused multiply-adds round differently (for GCC, CMakeLists.txt passes -ffp-contract=off)
#if defined(__clang__)
# pragma STDC FP_CONTRACT OFF
#elif defined(_MSC_VER)
# pragma fp_contract(off)
#endif

#if defined(_MSC_VER)
# define V8_CC_MSVC 1
#else
# define V8_CC_MSVC 0
#endif

#endif // __INCLUDED_DETMATH_SHIM_BUILD_CONFIG_H__
