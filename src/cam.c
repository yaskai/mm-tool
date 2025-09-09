#include <math.h>
#include "raylib.h"
#include "cam.h"

Rectangle GetCamView(Camera2D camera, int frame_w, int frame_h) {
	Vector2 tl = GetScreenToWorld2D((Vector2){-1024, -1024}, camera);
	Vector2 br = GetScreenToWorld2D((Vector2){frame_w+1024, frame_h+1024}, camera);

	Rectangle view = (Rectangle) {
		tl.x,
		tl.y,
		br.x * 2,
		br.y * 2 
	};
	
	return view;
}
