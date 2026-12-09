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

// NOTE: This file is #included directly at the end of quickjs.c (see patches/001-add-extensions.patch),
// so it can access the engine internals (JSShape / JSObject, and static helpers).

#include <quickjs-objectlayout.h>

// A JSObjectLayout is a reference to a hashed JSShape, built the way the engine builds the shapes
// of its own fixed-layout objects (ex. ctx->arguments_shape).
//
// NOTE: Only a hashed shape may be shared between objects. The engine copies a hashed shape that has
// other references before changing it, but changes an unhashed shape in place.
// The layout's own reference keeps the count above 1 while objects are created from it.

// (QuickJS-NG's JS_NewObjectFromShape has no `props` parameter)
#if defined(QUICKJS_NG)
# define JS_WZ_NewPlainObjectFromShape(ctx, sh) JS_NewObjectFromShape((ctx), (sh), JS_CLASS_OBJECT)
#else
# define JS_WZ_NewPlainObjectFromShape(ctx, sh) JS_NewObjectFromShape((ctx), (sh), JS_CLASS_OBJECT, NULL)
#endif

static inline JSShape *js_wz_layout_shape(JSObjectLayout *layout)
{
	return (JSShape *)layout;
}

JSObjectLayout *JS_NewObjectLayout(JSContext *ctx, const JSAtom *props, const int *prop_flags, int count)
{
	JSShape *sh;
	int i, j, prop_size, hash_size;

	if (count < 0 || count > JS_OBJECT_LAYOUT_MAX_PROPERTIES) {
		JS_ThrowRangeError(ctx, "invalid object layout property count");
		return NULL;
	}
	if (count > 0 && (!props || !prop_flags)) {
		JS_ThrowTypeError(ctx, "missing object layout properties");
		return NULL;
	}

	// Sized for `count` properties up front (the hash table as resize_properties sizes it)
	prop_size = max_int(count, JS_PROP_INITIAL_SIZE);
	hash_size = JS_PROP_INITIAL_HASH_SIZE;
	while (hash_size < prop_size) {
		hash_size *= 2;
	}
	sh = js_new_shape2(ctx, get_proto_obj(ctx->class_proto[JS_CLASS_OBJECT]), hash_size, prop_size);
	if (!sh) {
		return NULL;
	}

	for (i = 0; i < count; i++) {
		JSAtom atom = props[i];
		const JSShapeProperty *prs = get_shape_prop(sh);
		if (atom == JS_ATOM_NULL || __JS_AtomIsTaggedInt(atom)) {
			JS_ThrowTypeError(ctx, "invalid object layout property name");
			goto fail;
		}
		if ((prop_flags[i] & ~JS_PROP_C_W_E) != 0) {
			JS_ThrowTypeError(ctx, "invalid object layout property flags");
			goto fail;
		}
		for (j = 0; j < i; j++) {
			if (prs[j].atom == atom) {
				JS_ThrowTypeError(ctx, "duplicate object layout property name");
				goto fail;
			}
		}
		if (add_shape_property(ctx, &sh, NULL, atom, prop_flags[i])) {
			goto fail;
		}
	}
	return (JSObjectLayout *)sh;

fail:
	js_free_shape(ctx->rt, sh);
	return NULL;
}

void JS_FreeObjectLayout(JSContext *ctx, JSObjectLayout *layout)
{
	if (!layout) {
		return;
	}
	js_free_shape(ctx->rt, js_wz_layout_shape(layout));
}

int JS_GetObjectLayoutPropertyCount(const JSObjectLayout *layout)
{
	return layout ? ((const JSShape *)layout)->prop_count : 0;
}

JSValue JS_NewObjectFromLayout(JSContext *ctx, JSObjectLayout *layout, int count, JSValue *values)
{
	JSShape *sh = js_wz_layout_shape(layout);
	JSValue obj;
	JSObject *p;
	int i;

	if (!sh || count != sh->prop_count) {
		JS_ThrowTypeError(ctx, "object layout property count mismatch");
		goto fail;
	}
	if (sh->proto != get_proto_obj(ctx->class_proto[JS_CLASS_OBJECT])) {
		JS_ThrowTypeError(ctx, "object layout belongs to a different context");
		goto fail;
	}
	for (i = 0; i < count; i++) {
		if (unlikely(JS_IsException(values[i]))) {
			goto fail; // (the caller's exception is already pending)
		}
	}

	// (frees the shape reference passed to it on failure)
	obj = JS_WZ_NewPlainObjectFromShape(ctx, js_dup_shape(sh));
	if (unlikely(JS_IsException(obj))) {
		goto fail;
	}

	// NOTE: p->prop[] is uninitialized until this loop finishes, so nothing before that may allocate
	p = JS_VALUE_GET_OBJ(obj);
	for (i = 0; i < count; i++) {
		p->prop[i].u.value = values[i];
	}
	return obj;

fail:
	for (i = 0; i < count; i++) {
		JS_FreeValue(ctx, values[i]);
	}
	return JS_EXCEPTION;
}
