/* written by tools/port.py --mode translated from the [SWF] metadata and port.json: do not edit */
#include "platform/flash/flash_port.h"

static const FlashKey keys[] = {
	{PORT_BTN_A, 65536, "MenuState", NULL},
	{PORT_BTN_TOUCH, 65536, "MenuState", NULL},
	{PORT_BTN_X, 65536, "PlayState", "Crate Storm"},
	{PORT_BTN_Y, 65536, "PlayState", "Flixel Rider"},
	{PORT_BTN_L, 65536, "PlayState", "Blue Group"},
	{PORT_BTN_R, 65536, "PlayState", "Red Group"},
	{PORT_BTN_A, 65536, "PlayState", "Collide Groups"},
	{PORT_BTN_SELECT, 65536, "PlayState", "Quit"},
	{PORT_BTN_START, 32, NULL, NULL},
	{PORT_BTN_START, 13, NULL, NULL},
	{0, 0, NULL, NULL}};
static const char *const languages[] = {"en", "English", NULL};
const FlashGame Flash_game = {"Collisions Demo", "Preloader", 400, 300, 0x000000, 24.0, keys, {NULL, NULL, 0}, NULL, false, false, languages, NULL, false, false, false, false};
