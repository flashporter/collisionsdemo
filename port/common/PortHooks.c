/* Collisions Demo: the lower screen and the 3D depth of the hand port (game/port.c).
   ADAPTATION: Flash has no second screen and no stereo picture; the left eye is the original frame. */
#include "platform/flash/port_hooks.h"

/* the two groups are two layers: blue crates behind the screen, red ones in front; while "Collide Groups" is on they
   touch, so they share one layer */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL) { /* the title screen: "click to test" is the lower screen's */
		return !as3_is(object, &FlxText_class) || FlxText_get_size(object) >= 32;
	}
	if (object == (void *)s->elevator || object == (void *)s->flixelRider) {
		return true;
	}
	if (as3_is(object, &FlxButton_class)) {
		return false; /* the lower screen has them */
	}
	if (as3_is(object, &FlxText_class)) {
		*depth = -0.55f; /* in front of the red crates they are drawn over */
	} else if (!s->collideGroups) {
		*depth = ((const FlxObject *)object)->acceleration->x < 0 ? 0.5f : -0.5f; /* blue crates blow to the left */
	}
	return true;
}

/* the six buttons, large enough for a finger (the game is played with the mouse only) */
/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	PortHooks_text(dst, 0, 6, 320, "Collisions Demo", 16, 0xFFFFFFFFu, "center", NULL);
	if (PortHooks_buttons(dst, 16, 38, 288, 180) > 0) {
		PortHooks_text(dst, 0, 224, 320, "touch a button", 8, 0xFFA2A2A2u, "center", NULL);
	} else {
		PortHooks_start(dst, "Collisions Demo", "X / Y: Crate Storm / Flixel Rider\nL / R: blue / red crates on and off\nA: the groups hit each other\nSELECT: quit");
	}
	return true;
}
