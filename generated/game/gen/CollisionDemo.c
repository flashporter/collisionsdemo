/* CollisionDemo.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT CollisionDemo_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)Sprite_contentBox,
	.DisplayObject_solidRect = (void *)Sprite_solidRect,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.DisplayObject_dropPictures = (void *)DisplayObject_dropPictures,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.DisplayObject_renderLayered = (void *)DisplayObjectContainer_renderLayered,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_addPoints = (void *)DisplayObjectContainer_addPoints,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_underChildren = (void *)DisplayObjectContainer_underChildren,
	.DisplayObject_mouseHitTest = (void *)DisplayObject_mouseHitTest,
	.DisplayObject_staticText = (void *)DisplayObject_staticText,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_contentDrawn = (void *)Sprite_contentDrawn,
	.DisplayObject_contentPolygons = (void *)Sprite_contentPolygons,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.DisplayObject_filterReach = (void *)DisplayObjectContainer_filterReach,
	.EventDispatcher_nativeHears = (void *)DisplayObjectContainer_nativeHears,
	.DisplayObjectContainer_mouseArea = (void *)Sprite_mouseArea,
	.InteractiveObject_tabByItself = (void *)Sprite_tabByItself,
	.EventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef CollisionDemo_gcRefs[] = {
	{(uint16_t)offsetof(CollisionDemo, _listeners), 1},
	{(uint16_t)offsetof(CollisionDemo, _dispatchTarget), 1},
	{(uint16_t)offsetof(CollisionDemo, name), 0},
	{(uint16_t)offsetof(CollisionDemo, _mask), 0},
	{(uint16_t)offsetof(CollisionDemo, _maskOwner), 0},
	{(uint16_t)offsetof(CollisionDemo, _parent), 0},
	{(uint16_t)offsetof(CollisionDemo, loadedBy), 0},
	{(uint16_t)offsetof(CollisionDemo, blendMode), 0},
	{(uint16_t)offsetof(CollisionDemo, ownFilters), 0},
	{(uint16_t)offsetof(CollisionDemo, scrollRect), 0},
	{(uint16_t)offsetof(CollisionDemo, opaqueBackground), 1},
	{(uint16_t)offsetof(CollisionDemo, accessibilityProperties), 1},
	{(uint16_t)offsetof(CollisionDemo, scale9Grid), 0},
	{(uint16_t)offsetof(CollisionDemo, _clipBd), 0},
	{(uint16_t)offsetof(CollisionDemo, _filterBd), 0},
	{(uint16_t)offsetof(CollisionDemo, _filterSrcBd), 0},
	{(uint16_t)offsetof(CollisionDemo, _filterLocBd), 0},
	{(uint16_t)offsetof(CollisionDemo, _cacheBd), 0},
	{(uint16_t)offsetof(CollisionDemo, _ct), 0},
	{(uint16_t)offsetof(CollisionDemo, nativeProjection), 1},
	{(uint16_t)offsetof(CollisionDemo, _hitBox), 0},
	{(uint16_t)offsetof(CollisionDemo, holder), 0},
	{(uint16_t)offsetof(CollisionDemo, focusRect), 1},
	{(uint16_t)offsetof(CollisionDemo, contextMenu), 1},
	{(uint16_t)offsetof(CollisionDemo, accessibilityImplementation), 0},
	{(uint16_t)offsetof(CollisionDemo, _children), 0},
	{(uint16_t)offsetof(CollisionDemo, _outline), 0},
	{(uint16_t)offsetof(CollisionDemo, _still), 0},
	{(uint16_t)offsetof(CollisionDemo, hitArea), 0},
	{(uint16_t)offsetof(CollisionDemo, _soundTransform), 0},
	{(uint16_t)offsetof(CollisionDemo, _graphics), 0},
	{(uint16_t)offsetof(CollisionDemo, _dropTarget), 0},
	{(uint16_t)offsetof(CollisionDemo, _state), 0},
	{(uint16_t)offsetof(CollisionDemo, _mouse), 0},
	{(uint16_t)offsetof(CollisionDemo, _iState), 0},
	{(uint16_t)offsetof(CollisionDemo, _requestedState), 0},
	{(uint16_t)offsetof(CollisionDemo, _focus), 0},
	{(uint16_t)offsetof(CollisionDemo, _soundTray), 0},
	{(uint16_t)offsetof(CollisionDemo, _soundTrayBars), 0},
	{(uint16_t)offsetof(CollisionDemo, _debugger), 0},
	{(uint16_t)offsetof(CollisionDemo, _replay), 0},
	{(uint16_t)offsetof(CollisionDemo, _replayCancelKeys), 0},
	{(uint16_t)offsetof(CollisionDemo, _replayCallback), 1},
};
const As3Class CollisionDemo_class = {
	"CollisionDemo", &FlxGame_class, (void *(*)(void))CollisionDemo_new,
	.gvt = &CollisionDemo_gvt,
	.gcRefs = CollisionDemo_gcRefs,
	.gcRefCount = 43,
};

CollisionDemo *CollisionDemo_new(void)
{
	if (!CollisionDemo_inited)
		CollisionDemo_static_init();
	CollisionDemo *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &CollisionDemo_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	CollisionDemo_ctor(self);
	return self;
}

void CollisionDemo_ctor(CollisionDemo *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 400, 300, &MenuState_class, 1, 20, 20, false));
}

bool CollisionDemo_inited;
void CollisionDemo_static_init(void)
{
	if (CollisionDemo_inited)
		return;
	CollisionDemo_inited = true;
	FlxGame_static_init();
}
