#include <stdint.h>
#include "raylib.h"
#include "include/resource_dir.h"
#include "config.h"
#include "map.h"
#include "cam.h"
#include "cursor.h" 
#include "ui.h"

int main() {
	SetTraceLogLevel(LOG_ERROR);
	unsigned int ww = 1600, wh = 900, rr = 60;

	// Read configuration
	Config conf = (Config){0};
	if(ConfigRead(&conf, "settings.conf")) {
		ww = conf.window_w;
		wh = conf.window_h;
		rr = conf.refresh_rate;
	};

	// Open window
	SetConfigFlags(FLAG_WINDOW_HIGHDPI);
	InitWindow(ww, wh, "Raylib Project");
	SetTargetFPS(rr);

	Camera2D cam = (Camera2D) {
		.target = {0, 0},
		.offset = {ww * 0.5f, wh * 0.5f},
		.zoom = 0.5f,
		.rotation = 0
	};

	Rectangle cam_rec = (Rectangle){0, 0, ww, wh};

	Map map = (Map){0};
	map.cam_rec = &cam_rec;
	MapInit(&map);

	Cursor cursor = (Cursor){0};
	CursorInit(&cursor, &cam, &map);

	Ui ui = (Ui){0};
	UiInit(&ui, &conf, &map, &cursor);

	while(!WindowShouldClose()) {
		float delta_time = GetFrameTime();

		MapUpdate(&map);
		cam_rec = GetCamView(cam, ww, wh);
		CursorUpdate(&cursor, delta_time);

		BeginDrawing();
		ClearBackground(BLACK);
		
		// Draw with camera transformations
		BeginMode2D(cam);
	
		MapDraw(&map);

		// Draw with no transformations	
		EndMode2D();

		// Update and render ui elements
		UiUpdate(&ui);

		EndDrawing();
	}

	MapClose(&map);
	CloseWindow();

	return 0;
}

