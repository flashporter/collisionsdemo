/* flash/net/URLLoaderDataFormat.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *URLLoaderDataFormat_BINARY = "binary";
const char *URLLoaderDataFormat_TEXT = "text";
const char *URLLoaderDataFormat_VARIABLES = "variables";

const As3Class URLLoaderDataFormat_class = {
	"URLLoaderDataFormat", NULL, (void *(*)(void))URLLoaderDataFormat_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
	.qualified = "flash.net::URLLoaderDataFormat",
};

URLLoaderDataFormat *URLLoaderDataFormat_new(void)
{
	URLLoaderDataFormat *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLLoaderDataFormat_class;
	URLLoaderDataFormat_fields((URLLoaderDataFormat *)self);
	URLLoaderDataFormat_ctor(self);
	return self;
}

void URLLoaderDataFormat_ctor(URLLoaderDataFormat *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLLoaderDataFormat_fields(URLLoaderDataFormat *self)
{
}

void URLLoaderDataFormat_static_init(void)
{
}
