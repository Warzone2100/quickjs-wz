/*
 * QuickJS Object Layout Extensions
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

#ifndef QUICKJS_OBJECTLAYOUT_EXTENSIONS_H
#define QUICKJS_OBJECTLAYOUT_EXTENSIONS_H

#include <quickjs.h>

#ifdef __cplusplus
extern "C" {
#endif

// A JSObjectLayout describes a fixed list of own data properties (names and flags, in order),
// from which plain objects that have exactly those properties can be created in one step.
//
// Such an object is the same as one built with JS_NewObject and a JS_DefinePropertyValue call per property
// (an ordinary, extensible object with the context's Object.prototype).
// Adding, deleting or redefining its properties afterwards only affects that object.

typedef struct JSObjectLayout JSObjectLayout;

// The maximum number of properties in a layout
#define JS_OBJECT_LAYOUT_MAX_PROPERTIES 1024

// Creates a layout with `count` properties: props[i] is the name of the i-th property, and prop_flags[i] its flags
// (any combination of JS_PROP_CONFIGURABLE, JS_PROP_WRITABLE and JS_PROP_ENUMERABLE).
// - Names must be distinct, and must not be array indexes ("0", "1", ...).
// - The layout takes its own references to the atoms.
// - Both arrays may be NULL if count is 0.
//
// NOTE: The layout may only be used with ctx, and must be freed (JS_FreeObjectLayout) before ctx is.
// Objects created from it may outlive it.
//
// Returns NULL (with an exception pending) if the description is invalid, or on allocation failure.
JSObjectLayout *JS_NewObjectLayout(JSContext *ctx, const JSAtom *props, const int *prop_flags, int count);

// Frees a layout (NULL is ignored)
void JS_FreeObjectLayout(JSContext *ctx, JSObjectLayout *layout);

// The number of properties in a layout
int JS_GetObjectLayoutPropertyCount(const JSObjectLayout *layout);

// Creates an object from a layout: values[i] becomes the value of the layout's i-th property.
// `count` must equal the layout's property count. No script code is run.
//
// Takes ownership of the values (as JS_DefinePropertyValue does), including on failure.
// If one of them is JS_EXCEPTION, the call fails and leaves the pending exception as it is.
//
// Returns JS_EXCEPTION (with an exception pending) if count does not match,
// if the layout was created for a different context, or on allocation failure.
JSValue JS_NewObjectFromLayout(JSContext *ctx, JSObjectLayout *layout, int count, JSValue *values);

#ifdef __cplusplus
} /* extern "C" { */
#endif

#endif /* QUICKJS_OBJECTLAYOUT_EXTENSIONS_H */
