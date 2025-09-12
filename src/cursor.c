#include <math.h>
#include "raylib.h"
#include "raymath.h"
#include "cursor.h"

Vector2 pan_down_pos;

void CursorInit(Cursor *cursor, Camera2D *cam, Map *map) {
	cursor->cam = cam;
	cursor->map = map;
}

void CursorUpdate(Cursor *cursor, float dt) {
	cursor->screen_pos = GetMousePosition();
	cursor->world_pos = GetScreenToWorld2D(cursor->screen_pos, *cursor->cam);
	
	if(cursor->flags & CURSOR_LOCK_UI) return;

	CursorCamControls(cursor, dt);
	
	//if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
	if(IsKeyPressed(KEY_A)) {
		NodeAdd(cursor->map, cursor->world_pos);
	}

	int16_t hover_id = -1;
	for(uint8_t i = 0; i < cursor->map->node_count; i++) {
		Node *node = &cursor->map->nodes[i];

		//if((node->flags & NODE_ACTIVE) == 0) continue;
		
		node->flags &= ~NODE_HOVER;
		if(CheckCollisionPointCircle(cursor->world_pos, node->position, 128)) {
			hover_id = i;
			node->flags |= NODE_HOVER;
		}
	}
	
	if(hover_id > -1 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		cursor->map->selected_node = hover_id;
		cursor->map->nodes[hover_id].flags |= NODE_SELECTED;
	}
	
	if(hover_id > -1 && IsKeyPressed(KEY_X)) {
		NodeRemove(cursor->map, hover_id);
		cursor->map->selected_node = -1;
		hover_id = -1;
	}
	
	if(cursor->map->selected_node > -1 && hover_id > -1 && cursor->map->selected_node != hover_id) {
		if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
			EdgeAdd(cursor->map, cursor->map->selected_node, hover_id);
	}	
}

void CursorDraw(Cursor *cursor) {
}

void CursorCamControls(Cursor *cursor, float dt) {
	Camera2D *cam = cursor->cam;

	Vector2 prev = GetScreenToWorld2D(cursor->screen_pos, *cam);

	float scroll = GetMouseWheelMove();
	if(fabsf(scroll) > 0) {
		cam->zoom += scroll * 0.25f;
		cam->zoom = Clamp(cam->zoom, 0.2f, 2.0f);

		Vector2 next = GetScreenToWorld2D(cursor->screen_pos, *cam);

		Vector2 diff = Vector2Subtract(prev, next);
		cam->target = Vector2Add(cam->target, diff);
	}

	cursor->world_pos = GetScreenToWorld2D(cursor->screen_pos, *cam);
	
	//if(IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
	if(IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
		if((cursor->flags & CURSOR_PAN_CAM) == 0) pan_down_pos = cursor->world_pos;
		cursor->flags |= CURSOR_PAN_CAM;

		Vector2 diff = Vector2Subtract(pan_down_pos, cursor->world_pos);
		cam->target = Vector2Add(cam->target, diff);
	} else cursor->flags &= ~CURSOR_PAN_CAM;
}

