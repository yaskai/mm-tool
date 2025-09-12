#include "raylib.h"
#include "raymath.h"
#include "ui.h"

#define RAYGUI_IMPLEMENTATION
#include "include/raygui.h"
#undef RAYGUI_IMPLEMENTATION

#include "include/styles/style_dark.h"
#include "include/styles/style_bluish.h"

void UiInit(Ui *ui, Config *conf, Map *map, Cursor *cursor) {
	ui->flags = 0;

	ui->conf = conf;
	ui->map = map;
	ui->cursor = cursor;

	ui->inspector_rec = (Rectangle){ conf->window_w - 800, 0, conf->window_w - 800, conf->window_h };
	ui->room_bg_rec = (Rectangle){ ui->inspector_rec.x, ui->inspector_rec.y + 100, 800, 600 };
	
	ui->bg_dec_rec = (Rectangle){ ui->room_bg_rec.x, ui->inspector_rec.y + 700,  100, 50};
	ui->bg_inc_rec = (Rectangle){ ui->bg_dec_rec.x + 100, ui->inspector_rec.y + 700,  100, 50};

	ui->node_label_rec = (Rectangle){ ui->room_bg_rec.x + 32, ui->room_bg_rec.y - 64, 300, 50 };

	GuiLoadStyleDark();
	GuiSetStyle(DEFAULT, TEXT_SIZE, 40);
}

void UiUpdate(Ui *ui) {
	Map *map = ui->map;
	Cursor *cursor = ui->cursor;

	cursor->flags &= ~CURSOR_LOCK_UI;

	if(CheckCollisionPointRec(cursor->screen_pos, ui->inspector_rec))
		cursor->flags |= CURSOR_LOCK_UI;

	GuiPanel(ui->inspector_rec, "Room Inspector");

	if(IsKeyPressed(KEY_ENTER))
		ui->flags &= ~UI_RENAME_NODE;

	if(map->selected_node > -1) {
		Node *node = &map->nodes[map->selected_node];
		
		//DrawText(node->label, ui->room_bg_rec.x + 32, ui->room_bg_rec.y - 32, 20, RAYWHITE);
		DrawRectangleRec(ui->room_bg_rec, ColorAlpha(BLACK, 0.5f));

		if(GuiButton(ui->node_label_rec, ""))
			ui->flags ^= UI_RENAME_NODE;

		// Rename node
		GuiTextBox(ui->node_label_rec, node->label, 32, (ui->flags & UI_RENAME_NODE));

		// Draw background texture if available 
		if(node->bg_id > -1) { 
			Texture2D *bg = &map->backgrounds[node->bg_id];
			DrawTexturePro(*bg, (Rectangle){0, 0, bg->width, bg->height}, ui->room_bg_rec, (Vector2){0, 0}, 0, WHITE);
		}
		
		// Change room background
		if(GuiButton(ui->bg_dec_rec, TextFormat("#%d#", ICON_ARROW_LEFT_FILL))) {	
			node->bg_id--;
			if(node->bg_id < 0) node->bg_id = map->bg_list.count-1; 
		}

		if(GuiButton(ui->bg_inc_rec, TextFormat("#%d#", ICON_ARROW_RIGHT_FILL))) {	
			node->bg_id++;
			if(node->bg_id > map->bg_list.count-1) node->bg_id = 0; 
		}

		DrawRectangleRec((Rectangle){ui->bg_inc_rec.x + 100, ui->bg_inc_rec.y, 200, ui->bg_inc_rec.height}, ColorAlpha(BLACK, 0.8f));
		DrawText(TextFormat("background: %d", node->bg_id), ui->bg_inc_rec.x + 132, ui->bg_inc_rec.y + 16, 20, RAYWHITE);

		// Draw edge points in room
		for(uint8_t i = 0; i < node->edge_count; i++) {
			Edge *edge = &map->edges[node->edges[i]];

			uint8_t pos_id = (edge->nodes[0] == map->selected_node) ? 1 : 0;
			Vector2 pos_rel = Vector2Add(edge->points[pos_id], (Vector2){ ui->room_bg_rec.x, ui->room_bg_rec.y });

			DrawCircleV(pos_rel, 32, RAYWHITE);
			DrawCircleV(pos_rel, 28, BLACK);

			DrawText(map->nodes[edge->nodes[pos_id]].label, pos_rel.x, pos_rel.y + 40, 24, RAYWHITE);
		}
		
		// Move edge points in room
		for(uint8_t i = 0; i < node->edge_count; i++) {
			Edge *edge = &map->edges[node->edges[i]];
			
			uint8_t pos_id = (edge->nodes[0] == map->selected_node) ? 1 : 0;
			Vector2 pos_rel = Vector2Add(edge->points[pos_id], (Vector2){ ui->room_bg_rec.x, ui->room_bg_rec.y });

			if(CheckCollisionPointCircle(cursor->screen_pos, pos_rel, 32 + Vector2Length(GetMouseDelta()))) {
				if(IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
					edge->points[pos_id] = Vector2Subtract(cursor->screen_pos, (Vector2){ui->room_bg_rec.x, ui->room_bg_rec.y});
					edge->points[pos_id].x = Clamp(edge->points[pos_id].x, 32, 800 - 32); 
					edge->points[pos_id].y = Clamp(edge->points[pos_id].y, 32, 600 - 32); 
					break;
				}
			}
		}
	} else {
		DrawText(TextFormat("no room selected", map->selected_node), ui->room_bg_rec.x + 32, ui->room_bg_rec.y - 32, 20, RAYWHITE);
		DrawRectangleRec(ui->room_bg_rec, ColorAlpha(BLACK, 0.5f));
	}
}

