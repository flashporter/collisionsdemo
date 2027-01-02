/* flash/net/URLVariables.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef URLVariables_gcRefs[] = {
	{(uint16_t)offsetof(URLVariables, _dyn), 0},
};
const As3Class URLVariables_class = {
	"URLVariables", NULL, NULL,
	.gcRefs = URLVariables_gcRefs,
	.gcRefCount = 1,
	.qualified = "flash.net::URLVariables",
};

URLVariables *URLVariables_new(const char *source)
{
	URLVariables *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLVariables_class;
	URLVariables_fields((URLVariables *)self);
	URLVariables_ctor(self, source);
	return self;
}

void URLVariables_ctor(URLVariables *self, const char *source)
{
	if (source != NULL) {
		URLVariables_decode((URLVariables *)self, source);
	}
}

void URLVariables_decode(URLVariables *self, const char *source)
{
	As3List *pairs = NULL;
	int32_t i = 0;
	const char *pair = NULL;
	int32_t eq = 0;
	const char *name = NULL;
	const char *value = NULL;
	Any old = ANY_UNDEF;
	AS3_SELF(self);
	pairs = as3_str_split(AS3_NN(const char *, source), "&", 0x7fffffff);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, pairs))); i++) {
		pair = any_coerce_str(List_get(pairs, i));
		eq = as3_str_indexOf(AS3_NN(const char *, pair), "=", 0);
		if (eq < 0) {
			as3_throw(any_obj(Error_new("Error #2101: The String passed to URLVariables.decode() must be a URL-encoded query string containing name/value pairs.", 2101)));
		}
		name = URLVariables_text(as3_str_substring(AS3_NN(const char *, pair), 0, eq));
		value = URLVariables_text(as3_str_substring(AS3_NN(const char *, pair), (Number)(((int64_t)eq + 1)), 0x7fffffff));
		old = dyn_index_in(&URLVariables_class, any_obj(self), any_str(name));
		if (any_strict_eq(old, ANY_UNDEF)) {
			dyn_index_set_in(&URLVariables_class, any_obj(self), any_str(name), any_str(value));
		} else if (as3_is(any_to_inst(old), &As3List_class)) {
			List_push(AS3_NN(As3List *, ((As3List *)as3_as(any_to_inst(old), &As3List_class))), any_str(value));
		} else {
			dyn_index_set_in(&URLVariables_class, any_obj(self), any_str(name), any_obj(LIST(old, any_str(value))));
		}
	}
}

/* %XX as UTF-8 (unescape read each byte as a character: %C3%BC was "Ã¼"; audit, T_AuditLib). A "%" that is no such code */
/* stays as it is ("100%"): decodeURIComponent throws an error at one */
const char *URLVariables_text(const char *volatile value)
{
	As3List *volatile part = NULL;
	int32_t volatile i = 0;
	As3List *_t1;
	int32_t _t2;
	const char *_t3;
	value = List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, value), "+", 0x7fffffff)), " ");
	part = as3_str_split(AS3_NN(const char *, value), "%", 0x7fffffff);
	for (i = 1; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, part))); i++) {
		_t1 = part, _t2 = i, _t3 = AS3_CAT(as3_str_add_any((((URLVariables_isHex(any_coerce_str(List_get(part, i)), 0) && URLVariables_isHex(any_coerce_str(List_get(part, i)), 1)) ? "%" : "%25")), List_get(part, i))), List_set(_t1, _t2, any_str(_t3));
	}
	value = List_join(AS3_NN(As3List *, part), "");
	{
		As3Try _try4;
		bool _try4_pass = false;
		as3_try_enter(&_try4);
		if (setjmp(_try4.jb) == 0) {
			{ const char *_ret = pkgfn_decodeURIComponent_call(value);
			as3_try_leave();
			return _ret; }
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try4.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try4.error, &Error_class);
			(void)e;
			/* bytes that are no UTF-8 */
		}
		else
			_try4_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try4_pass)
			as3_throw(_try4.error);
	}
	return pkgfn_unescape_call(value);
	return NULL;
}

bool URLVariables_isHex(const char *value, int32_t at)
{
	return ((at < as3_strlen(AS3_NN(const char *, value))) && (as3_str_indexOf("0123456789abcdefABCDEF", as3_str_charAt(AS3_NN(const char *, value), at), 0) >= 0));
	return false;
}

const char *URLVariables_toString(URLVariables *self)
{
	As3List *out = NULL;
	const char *k = NULL;
	Any v = ANY_UNDEF;
	int32_t i = 0;
	uint32_t _i1;
	As3List *_l1;
	Any _o1;
	uint32_t _d1;
	AS3_SELF(self);
	out = List_new();
	for (_o1 = any_obj(self), _d1 = as3_dictDeletes, _l1 = any_keys(_o1), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (any_key_gone(_o1, _l1, _i1, _d1)) {
			continue;
		}
		k = any_coerce_str(List_get(_l1, _i1));
		v = dyn_index_in(&URLVariables_class, any_obj(self), any_str(k));
		if (as3_is(any_to_inst(v), &As3List_class)) {
			for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, ((As3List *)as3_as(any_to_inst(v), &As3List_class))))); i++) {
				List_push(AS3_NN(As3List *, out), any_str(AS3_CAT(pkgfn_encodeURIComponent_call(k), "=", pkgfn_encodeURIComponent_call(any_String(dyn_index_n(&URLVariables_class, v, i))))));
			}
		} else {
			List_push(AS3_NN(As3List *, out), any_str(AS3_CAT(pkgfn_encodeURIComponent_call(k), "=", pkgfn_encodeURIComponent_call(any_String(v)))));
		}
	}
	return List_join(AS3_NN(As3List *, out), "&");
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLVariables_fields(URLVariables *self)
{
}

void URLVariables_static_init(void)
{
}
