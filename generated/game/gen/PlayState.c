/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState_elevatorPNG[] = "assets/elevator.png";
const char PlayState_cratePNG[] = "assets/crate.png";
const char PlayState_flixelRiderPNG[] = "assets/flixelLogo.png";
static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, topText), 0},
	{(uint16_t)offsetof(PlayState, elevator), 0},
	{(uint16_t)offsetof(PlayState, crate), 0},
	{(uint16_t)offsetof(PlayState, crateStormGroup), 0},
	{(uint16_t)offsetof(PlayState, crateStormGroup2), 0},
	{(uint16_t)offsetof(PlayState, crateStormMegaGroup), 0},
	{(uint16_t)offsetof(PlayState, flixelRider), 0},
	{(uint16_t)offsetof(PlayState, crateStorm), 0},
	{(uint16_t)offsetof(PlayState, crateStormG1), 0},
	{(uint16_t)offsetof(PlayState, crateStormG2), 0},
	{(uint16_t)offsetof(PlayState, quitButton), 0},
	{(uint16_t)offsetof(PlayState, flxRiderButton), 0},
	{(uint16_t)offsetof(PlayState, groupCollision), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 16,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->numCrates = 100;
	self->isCrateStormOn = true;
	self->isFlxRiderOn = false;
	self->collideGroups = false;
	self->redGroup = true;
	self->blueGroup = true;
	self->rising = true;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	int32_t i = 0;
	FlxSprite *_t1;
	bool _t2;
	Number _t3;
	FlxSprite *_t4;
	FlxSprite *_t5;
	Number _t6;
	FlxSprite *_t7;
	FlxSprite *_t8;
	FlxSprite *_t9;
	FlxSprite *_t10;
	bool _t11;
	AS3_SELF(self);
	/* Kick the framerate back up */
	FlxG_set_framerate(60);
	FlxG_set_flashFramerate(60);
	/* Let's setup our elevator, for some wonderful crate bashing goodness */
	AS3_STORE_FIELD(FlxSprite *, self, self->elevator, FlxSprite_new(((((Number)FlxG_width / 2)) - 100), 250, PlayState_elevatorPNG));
	/* Make it able to collide, and make sure it's not tossed around */
	_t1 = self->elevator, FlxObject_set_solid((FlxObject *)_t1, (_t2 = (AS3_NN(FlxSprite *, self->elevator)->immovable = true)));
	/* And add it to the state */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->elevator);
	/* Now lets get some crates to smash around, normally I would use an emitter for this */
	/* kind of scene, but for this demo I wanted to use regular sprites */
	/* (See ParticlesDemo for an example of an emitter with colliding particles) */
	/* We'll need a group to place everything in - this helps a lot with collisions */
	AS3_STORE_FIELD(FlxGroup *, self, self->crateStormGroup, FlxGroup_new(0));
	for (i = 0; i < self->numCrates; i++) {
		AS3_STORE_FIELD(FlxSprite *, self, self->crate, (_t3 = (((FlxG_random() * 200)) + 100), FlxSprite_new(_t3, 20, NULL)));
		FlxSprite_loadRotatedGraphic((FlxSprite *)self->crate, PlayState_cratePNG, 16, 0, false, false);
		/* This loads in a graphic, and 'bakes' some rotations in so we don't waste resources computing real rotations later */
		_t4 = self->crate, AS3_NN(FlxSprite *, _t4)->angularVelocity = ((FlxG_random() * 50) - 150);
		/* Make it spin a tad */
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->acceleration)->y = 300;
		/* Gravity */
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->acceleration)->x = (-50);
		/* Some wind for good measure */
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->maxVelocity)->y = 500;
		/* Don't fall at 235986mph */
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->maxVelocity)->x = 200;
		/* "      fly  "  " */
		_t5 = self->crate, AS3_NN(FlxSprite *, _t5)->elasticity = FlxG_random();
		/* Let's make them all bounce a little bit differently */
		FlxGroup_add((FlxGroup *)self->crateStormGroup, (FlxBasic *)self->crate);
	}
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->crateStormGroup);
	/* And another group, this time - Red crates */
	AS3_STORE_FIELD(FlxGroup *, self, self->crateStormGroup2, FlxGroup_new(0));
	for (i = 0; i < self->numCrates; i++) {
		AS3_STORE_FIELD(FlxSprite *, self, self->crate, (_t6 = (((FlxG_random() * 200)) + 100), FlxSprite_new(_t6, 20, NULL)));
		FlxSprite_loadRotatedGraphic((FlxSprite *)self->crate, PlayState_cratePNG, 16, 1, false, false);
		_t7 = self->crate, AS3_NN(FlxSprite *, _t7)->angularVelocity = ((FlxG_random() * 50) - 150);
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->acceleration)->y = 300;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->acceleration)->x = 50;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->maxVelocity)->y = 500;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->crate)->maxVelocity)->x = 200;
		_t8 = self->crate, AS3_NN(FlxSprite *, _t8)->elasticity = FlxG_random();
		FlxGroup_add((FlxGroup *)self->crateStormGroup2, (FlxBasic *)self->crate);
	}
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->crateStormGroup2);
	/* Now what we're going to do here is add both of those groups to a new containter group */
	/* This is useful if you had something like, coins, enemies, special tiles, etc.. that would all need */
	/* to check for overlaps with something like a player. */
	AS3_STORE_FIELD(FlxGroup *, self, self->crateStormMegaGroup, FlxGroup_new(0));
	FlxGroup_add((FlxGroup *)self->crateStormMegaGroup, (FlxBasic *)self->crateStormGroup);
	FlxGroup_add((FlxGroup *)self->crateStormMegaGroup, (FlxBasic *)self->crateStormGroup2);
	/* Cute little flixel logo that will ride the elevator */
	AS3_STORE_FIELD(FlxSprite *, self, self->flixelRider, FlxSprite_new(((((Number)FlxG_width / 2)) - 13), 0, PlayState_flixelRiderPNG));
	_t9 = self->flixelRider, FlxObject_set_solid((FlxObject *)_t9, (_t11 = ((_t10 = self->flixelRider, AS3_NN(FlxSprite *, _t10)->visible = (AS3_NN(FlxSprite *, self->flixelRider)->exists = false)))));
	/* But we don't want him on screen just yet... */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->flixelRider)->acceleration)->y = 800;
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->flixelRider);
	/* This is for the text at the top of the screen */
	AS3_STORE_FIELD(FlxText *, self, self->topText, FlxText_new(0, 2, FlxG_width, "Welcome", true));
	FlxText_set_alignment(self->topText, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->topText);
	/* Lets make a bunch of buttons! YEAH!!! */
	AS3_STORE_FIELD(FlxButton *, self, self->crateStorm, FlxButton_new(2, (Number)(((int64_t)FlxG_height - 22)), "Crate Storm", any_fn(self, (void *)PlayState_onCrateStorm)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->crateStorm);
	AS3_STORE_FIELD(FlxButton *, self, self->flxRiderButton, FlxButton_new(82, (Number)(((int64_t)FlxG_height - 22)), "Flixel Rider", any_fn(self, (void *)PlayState_onFlixelRider)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->flxRiderButton);
	AS3_STORE_FIELD(FlxButton *, self, self->crateStormG1, FlxButton_new(162, (Number)(((int64_t)FlxG_height - 22)), "Blue Group", any_fn(self, (void *)PlayState_onBlue)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->crateStormG1);
	AS3_STORE_FIELD(FlxButton *, self, self->crateStormG2, FlxButton_new(242, (Number)(((int64_t)FlxG_height - 22)), "Red Group", any_fn(self, (void *)PlayState_onRed)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->crateStormG2);
	AS3_STORE_FIELD(FlxButton *, self, self->groupCollision, FlxButton_new(202, (Number)(((int64_t)FlxG_height - 42)), "Collide Groups", any_fn(self, (void *)PlayState_onCollideGroups)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->groupCollision);
	AS3_STORE_FIELD(FlxButton *, self, self->quitButton, FlxButton_new(320, (Number)(((int64_t)FlxG_height - 22)), "Quit", any_fn(self, (void *)PlayState_onQuit)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->quitButton);
	/* And lets get the flixel cursor visible again */
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	flash_ui_Mouse_hide();
}

void PlayState_update(PlayState *self)
{
	FlxSprite *a = NULL;
	uint32_t _i1;
	As3List *_l1;
	uint32_t _i2;
	As3List *_l2;
	AS3_SELF(self);
	/* This is just to make the text at the top fade out */
	if (FlxSprite_get_alpha((FlxSprite *)self->topText) > 0) {
		FlxSprite_set_alpha((FlxSprite *)self->topText, (FlxSprite_get_alpha((FlxSprite *)self->topText) - .01));
	}
	/* Here we'll make the elevator rise and fall - all of the constants chosen here are just after tinkering */
	if (self->rising) {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->elevator)->velocity)->y -= 10;
	} else {
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->elevator)->velocity)->y += 10;
	}
	if (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->elevator)->velocity)->y == (-300)) {
		self->rising = false;
	} else if (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->elevator)->velocity)->y == 300) {
		self->rising = true;
	}
	/* Run through the groups, and if a crate is off screen, get it back! */
	for (_l1 = list_values(AS3_NN(FlxGroup *, self->crateStormGroup)->members), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (!list_has_item(_l1, _i1))
			continue;
		a = AS3_ITEM_TO(FlxSprite *, List_get(_l1, _i1), List_getObj(_l1, _i1), &FlxSprite_class);
		if (AS3_NN(FlxSprite *, a)->x < (-10)) {
			AS3_NN(FlxSprite *, a)->x = 400;
		}
		if (AS3_NN(FlxSprite *, a)->x > 400) {
			AS3_NN(FlxSprite *, a)->x = (-10);
		}
		if (AS3_NN(FlxSprite *, a)->y > 300) {
			AS3_NN(FlxSprite *, a)->y = (-10);
		}
	}
	for (_l2 = list_values(AS3_NN(FlxGroup *, self->crateStormGroup2)->members), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
		if (!list_has_item(_l2, _i2))
			continue;
		a = AS3_ITEM_TO(FlxSprite *, List_get(_l2, _i2), List_getObj(_l2, _i2), &FlxSprite_class);
		if (AS3_NN(FlxSprite *, a)->x > 400) {
			AS3_NN(FlxSprite *, a)->x = (-10);
		}
		if (AS3_NN(FlxSprite *, a)->x < (-10)) {
			AS3_NN(FlxSprite *, a)->x = 400;
		}
		if (AS3_NN(FlxSprite *, a)->y > 300) {
			AS3_NN(FlxSprite *, a)->y = (-10);
		}
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	/* Here we call our simple collide() function, what this does is checks to see if there is a collision */
	/* between the two objects specified, But if you pass in a group then it checks the group against the object, */
	/* or group against a group, You can even check a group of groups against an object - You can see the possibilities this presents. */
	/* To use it, simply call FlxG.collide(Group/Object1, Group/Object2, Notification(optional)) */
	/* If you DO pass in a notification it will fire the function you created when two objects collide - allowing for even more functionality. */
	if (self->collideGroups) {
		FlxG_collide((FlxBasic *)self->crateStormGroup, (FlxBasic *)self->crateStormGroup2, any_obj(NULL));
	}
	if (self->isCrateStormOn) {
		FlxG_collide((FlxBasic *)self->elevator, (FlxBasic *)self->crateStormMegaGroup, any_obj(NULL));
	}
	if (self->isFlxRiderOn) {
		FlxG_collide((FlxBasic *)self->elevator, (FlxBasic *)self->flixelRider, any_obj(NULL));
	}
	/* We don't specify a callback here, because we aren't doing anything super specific - just using the default collide method. */
}

/* This calls our friend the Flixel Rider into play */
void PlayState_onFlixelRider(PlayState *self)
{
	FlxGroup *_t1;
	FlxGroup *_t2;
	FlxSprite *_t3;
	FlxSprite *_t4;
	bool _t5;
	FlxSprite *_t6;
	AS3_SELF(self);
	if (!self->isFlxRiderOn) {
		self->isFlxRiderOn = true;
		/* Make the state aware that Flixel Rider is here */
		self->isCrateStormOn = false;
		/* Tell the state that the crates are off as of right now */
		_t1 = self->crateStormGroup, AS3_NN(FlxGroup *, _t1)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup)->exists = false);
		/* Turn off the Blue crates */
		_t2 = self->crateStormGroup2, AS3_NN(FlxGroup *, _t2)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup2)->exists = false);
		/* Turn off the Red crates */
		_t3 = self->flixelRider, FlxObject_set_solid((FlxObject *)_t3, (_t5 = ((_t4 = self->flixelRider, AS3_NN(FlxSprite *, _t4)->visible = (AS3_NN(FlxSprite *, self->flixelRider)->exists = true)))));
		/* Turn on the Flixel Rider */
		_t6 = self->flixelRider, AS3_NN(FlxSprite *, _t6)->y = (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->flixelRider)->velocity)->y = 0);
		/* Reset him at the top of the screen(Dont be like me and have him appear under the elevator :P) */
		AS3_NN(FlxButton *, self->crateStormG1)->visible = false;
		/* Turn off the button for toggling the Blue group */
		AS3_NN(FlxButton *, self->crateStormG2)->visible = false;
		/* Turn ooff the button for toggling the Red group */
		AS3_NN(FlxButton *, self->groupCollision)->visible = false;
		/* Turn off the button for toggling group collision */
		FlxText_set_text(self->topText, "Flixel Elevator Rider!");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* Enable the CRATE STOOOOOORM! */
void PlayState_onCrateStorm(PlayState *self)
{
	FlxGroup *_t1;
	FlxGroup *_t2;
	FlxSprite *_t3;
	FlxSprite *_t4;
	bool _t5;
	AS3_SELF(self);
	self->isCrateStormOn = true;
	self->isFlxRiderOn = false;
	if (self->blueGroup) {
		_t1 = self->crateStormGroup, AS3_NN(FlxGroup *, _t1)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup)->exists = true);
	}
	if (self->redGroup) {
		_t2 = self->crateStormGroup2, AS3_NN(FlxGroup *, _t2)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup2)->exists = true);
	}
	_t3 = self->flixelRider, FlxObject_set_solid((FlxObject *)_t3, (_t5 = ((_t4 = self->flixelRider, AS3_NN(FlxSprite *, _t4)->visible = (AS3_NN(FlxSprite *, self->flixelRider)->exists = false)))));
	AS3_NN(FlxButton *, self->crateStormG1)->visible = true;
	AS3_NN(FlxButton *, self->crateStormG2)->visible = true;
	if (self->blueGroup && self->redGroup) {
		AS3_NN(FlxButton *, self->groupCollision)->visible = true;
	}
	FlxText_set_text(self->topText, "CRATE STOOOOORM!");
	FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
}

/* Toggle the Blue group */
void PlayState_onBlue(PlayState *self)
{
	FlxSprite *a = NULL;
	FlxGroup *_t1;
	uint32_t _i2;
	As3List *_l2;
	AS3_SELF(self);
	self->blueGroup = !self->blueGroup;
	_t1 = self->crateStormGroup, AS3_NN(FlxGroup *, _t1)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup)->exists = !(AS3_NN(FlxGroup *, self->crateStormGroup)->exists));
	for (_l2 = list_values(AS3_NN(FlxGroup *, self->crateStormGroup)->members), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
		if (!list_has_item(_l2, _i2))
			continue;
		a = AS3_ITEM_TO(FlxSprite *, List_get(_l2, _i2), List_getObj(_l2, _i2), &FlxSprite_class);
		FlxObject_set_solid((FlxObject *)a, !(FlxObject_get_solid((FlxObject *)a)));
		/* Run through and make them not collide - I'm not sure if this is neccesary */
	}
	if (self->blueGroup && self->redGroup) {
		AS3_NN(FlxButton *, self->groupCollision)->visible = true;
	} else {
		AS3_NN(FlxButton *, self->groupCollision)->visible = false;
	}
	if (!self->blueGroup) {
		FlxText_set_text(self->topText, "Blue Group: Disabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	} else {
		FlxText_set_text(self->topText, "Blue Group: Enabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* Toggle the Red group */
void PlayState_onRed(PlayState *self)
{
	FlxSprite *a = NULL;
	FlxGroup *_t1;
	uint32_t _i2;
	As3List *_l2;
	AS3_SELF(self);
	self->redGroup = !self->redGroup;
	_t1 = self->crateStormGroup2, AS3_NN(FlxGroup *, _t1)->visible = (AS3_NN(FlxGroup *, self->crateStormGroup2)->exists = !(AS3_NN(FlxGroup *, self->crateStormGroup2)->exists));
	for (_l2 = list_values(AS3_NN(FlxGroup *, self->crateStormGroup2)->members), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
		if (!list_has_item(_l2, _i2))
			continue;
		a = AS3_ITEM_TO(FlxSprite *, List_get(_l2, _i2), List_getObj(_l2, _i2), &FlxSprite_class);
		FlxObject_set_solid((FlxObject *)a, !(FlxObject_get_solid((FlxObject *)a)));
	}
	if (self->blueGroup && self->redGroup) {
		AS3_NN(FlxButton *, self->groupCollision)->visible = true;
	} else {
		AS3_NN(FlxButton *, self->groupCollision)->visible = false;
	}
	if (!self->redGroup) {
		FlxText_set_text(self->topText, "Red Group: Disabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	} else {
		FlxText_set_text(self->topText, "Red Group: Enabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* Toggle the group collision */
void PlayState_onCollideGroups(PlayState *self)
{
	AS3_SELF(self);
	self->collideGroups = !self->collideGroups;
	if (!self->collideGroups) {
		FlxText_set_text(self->topText, "Group Collision: Disabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	} else {
		FlxText_set_text(self->topText, "Group Collision: Enabled");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* This just quits - state.destroy() is automatically called upon state changing */
void PlayState_onQuit(PlayState *self)
{
	AS3_SELF(self);
	FlxG_switchState((FlxState *)MenuState_new());
}

void PlayState_static_init(void)
{
}
