#include <stdint.h>
#include "raylib.h"
#include "map.h"

#ifndef CURSOR_H_
#define CURSOR_H_

#define CURSOR_LOCK_UI		0x01
#define CURSOR_PAN_CAM		0x02
#define CURSOR_MAKE_EDGE	0x04 

typedef struct {
	uint8_t flags;

	Vector2 world_pos;
	Vector2 screen_pos;

	Vector2 click_pos;

	Camera2D *cam;
	Map *map;
} Cursor;

void CursorInit(Cursor *cursor, Camera2D *cam, Map *map);
void CursorUpdate(Cursor *cursor, float dt);
void CursorDraw(Cursor *cursor);

void CursorCamControls(Cursor *cursor, float dt);

#endif
