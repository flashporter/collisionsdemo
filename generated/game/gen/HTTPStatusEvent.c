/* flash/events/HTTPStatusEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *HTTPStatusEvent_HTTP_STATUS = "httpStatus";
const char *HTTPStatusEvent_HTTP_RESPONSE_STATUS = "httpResponseStatus";

static const GameVT HTTPStatusEvent_gvt = {
	.Event_clone = (void *)HTTPStatusEvent_clone,
	.Event_toString = (void *)Event_toString,
};
static const As3GcRef HTTPStatusEvent_gcRefs[] = {
	{(uint16_t)offsetof(HTTPStatusEvent, type), 0},
	{(uint16_t)offsetof(HTTPStatusEvent, target), 1},
	{(uint16_t)offsetof(HTTPStatusEvent, currentTarget), 1},
	{(uint16_t)offsetof(HTTPStatusEvent, responseURL), 0},
	{(uint16_t)offsetof(HTTPStatusEvent, responseHeaders), 0},
};
const As3Class HTTPStatusEvent_class = {
	"HTTPStatusEvent", &Event_class, NULL,
	.gvt = &HTTPStatusEvent_gvt,
	.gcRefs = HTTPStatusEvent_gcRefs,
	.gcRefCount = 5,
	.qualified = "flash.events::HTTPStatusEvent",
};

HTTPStatusEvent *HTTPStatusEvent_new(const char *type, bool bubbles, bool cancelable, int32_t status, bool redirected)
{
	HTTPStatusEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &HTTPStatusEvent_class;
	Event_fields((Event *)self);
	HTTPStatusEvent_fields((HTTPStatusEvent *)self);
	HTTPStatusEvent_ctor(self, type, bubbles, cancelable, status, redirected);
	return self;
}

void HTTPStatusEvent_ctor(HTTPStatusEvent *self, const char *type, bool bubbles, bool cancelable, int32_t status, bool redirected)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	self->status = status;
	self->redirected = redirected;
}

Event *HTTPStatusEvent_clone(HTTPStatusEvent *self)
{
	HTTPStatusEvent *e = NULL;
	AS3_SELF(self);
	/* the fields the constructor does not take, or they are lost when an event is dispatched again (audit DR4) */
	e = HTTPStatusEvent_new(self->type, self->bubbles, self->cancelable, self->status, self->redirected);
	AS3_STORE_FIELD(const char *, AS3_NN(HTTPStatusEvent *, e), AS3_NN(HTTPStatusEvent *, e)->responseURL, self->responseURL);
	AS3_STORE_FIELD(As3List *, AS3_NN(HTTPStatusEvent *, e), AS3_NN(HTTPStatusEvent *, e)->responseHeaders, self->responseHeaders);
	return (Event *)e;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void HTTPStatusEvent_fields(HTTPStatusEvent *self)
{
	AS3_STORE_FIELD(As3List *, self, self->responseHeaders, List_new());
	self->redirected = false;
}

void HTTPStatusEvent_static_init(void)
{
}
