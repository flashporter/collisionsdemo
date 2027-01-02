/* decodeURIComponent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_decodeURIComponent_class = {
	"pkgfn_decodeURIComponent", NULL, (void *(*)(void))pkgfn_decodeURIComponent_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_decodeURIComponent *pkgfn_decodeURIComponent_new(void)
{
	pkgfn_decodeURIComponent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_decodeURIComponent_class;
	pkgfn_decodeURIComponent_ctor(self);
	return self;
}

/* the top-level function's signature in Flash (avmplus actionscript.lang.as: uri:String="undefined"); a */
/* null String (from undefined or null: coerce_s) is read as "null" (Toplevel::decodeURIComponent: if (!uri) */
/* uri = core->knull; T_UriNull) */
void pkgfn_decodeURIComponent_ctor(pkgfn_decodeURIComponent *self)
{
}

/* the top-level function's signature in Flash (avmplus actionscript.lang.as: uri:String="undefined"); a */
/* null String (from undefined or null: coerce_s) is read as "null" (Toplevel::decodeURIComponent: if (!uri) */
/* uri = core->knull; T_UriNull) */
const char *pkgfn_decodeURIComponent_call(const char *uri)
{
	return URICodec_decode(((uri == NULL) ? "null" : uri), "");
	return NULL;
}

void pkgfn_decodeURIComponent_static_init(void)
{
}
