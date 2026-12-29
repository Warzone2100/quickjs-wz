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
#ifndef __INCLUDED_DETMATH_SHIM_MACROS_H__
#define __INCLUDED_DETMATH_SHIM_MACROS_H__

#include <cstdint>
#include <cstring>

#define V8_INLINE inline
#define V8_WARN_UNUSED_RESULT

namespace v8 {
namespace base {

template <class Dest, class Source>
inline Dest bit_cast(const Source &source)
{
	static_assert(sizeof(Dest) == sizeof(Source), "bit_cast needs types of the same size");
	Dest dest;
	memcpy(&dest, &source, sizeof(dest));
	return dest;
}

} // namespace base
} // namespace v8

#endif // __INCLUDED_DETMATH_SHIM_MACROS_H__
