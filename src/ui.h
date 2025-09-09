#include <stdint.h>
#include "raylib.h"
#include "config.h"
#include "map.h"
#include "cursor.h"

#ifndef UI_H
#define UI_H

#define UI_RENAME_NODE	 0x01

typedef struct {
	uint8_t flags;
	
	Config *conf;
	Map *map;
	Cursor *cursor;

	Rectangle inspector_rec;
	Rectangle room_bg_rec;

	Rectangle bg_dec_rec;
	Rectangle bg_inc_rec;

	Rectangle node_label_rec;
} Ui;

void UiInit(Ui *ui, Config *conf, Map *map, Cursor *cursor);
void UiUpdate(Ui *ui);

#endif // !UI_H
