/* MenuState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT MenuState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)MenuState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)MenuState_create,
};
static const As3GcRef MenuState_gcRefs[] = {
	{(uint16_t)offsetof(MenuState, cameras), 0},
	{(uint16_t)offsetof(MenuState, members), 0},
	{(uint16_t)offsetof(MenuState, _sortIndex), 0},
};
const As3Class MenuState_class = {
	"MenuState", &FlxState_class, (void *(*)(void))MenuState_new,
	.gvt = &MenuState_gvt,
	.gcRefs = MenuState_gcRefs,
	.gcRefCount = 3,
};

MenuState *MenuState_new(void)
{
	MenuState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MenuState_class;
	self->length = NAN;
	MenuState_ctor(self);
	return self;
}

void MenuState_ctor(MenuState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void MenuState_create(MenuState *self)
{
	FlxText *t = NULL;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	/* For the purposes of the demo we'll have the framerate ultra low */
	/* so that we don't eat processor power away from any other SWF's on the page. */
	FlxG_set_framerate(10);
	FlxG_set_flashFramerate(10);
	t = FlxText_new(0, (((Number)FlxG_height / 2) - 40), FlxG_width, "Collision and\n Grouping Demo", true);
	FlxText_set_size(t, 32);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	t = (_t1 = (((Number)FlxG_width / 2) - 100), _t2 = (Number)(((int64_t)FlxG_height - 30)), FlxText_new(_t1, _t2, 200, NativeText_lang("MenuState.create#3", "click to test"), true));
	FlxText_set_size(t, 16);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	/* The Flixel mouse cursor looks awfully laggy with the framerate */
	/* so low, so we'll hide it away. */
	Mouse_hide((Mouse *)FlxG_mouse);
	flash_ui_Mouse_show();
}

void MenuState_update(MenuState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_update((FlxGroup *)self));
	if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
		FlxG_switchState((FlxState *)PlayState_new());
	}
}

void MenuState_static_init(void)
{
}
