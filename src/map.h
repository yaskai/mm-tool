#include <stdint.h>
#include "raylib.h"

#ifndef MAP_H_
#define MAP_H_

#define NODE_TEX_WIDTH	800
#define NODE_TEX_HEIGHT	600

#define NODE_ACTIVE		0x01
#define NODE_SELECTED	0x02
#define NODE_HOVER		0x04

#define EDGE_ACTIVE		0x01

typedef struct {
	uint8_t flags;
	int16_t nodes[2];		// Indices of connected nodes
	Vector2 points[2];		// Start and end positions
} Edge;

typedef struct {
	uint8_t flags;			// Bit flags
	uint8_t id;				// Node's index
	uint8_t edge_count;		// Number of connected edges

	short bg_id;			// Index of background image to use, -1 for none
	
	Vector2 position;		// Position in editor view

	int16_t edges[8];		// Indices of connected edges

	char label[32];			// Editor label
} Node;

typedef struct {
	uint8_t node_count;
	uint8_t edge_count;

	int16_t selected_node;	// Index of currently selected node, -1 for none

	FilePathList bg_list;

	Node nodes[UINT8_MAX];
	Edge edges[UINT8_MAX];

	Rectangle *cam_rec;

	Texture2D backgrounds[32];
} Map;

void MapInit(Map *map);
void MapUpdate(Map *map);
void MapDraw(Map *map);
void MapClose(Map *map);

void MapRead(Map *map, char *file_path);
void MapWrite(Map *map, char *file_path);

typedef void(*ParseLineFn)(Map *map, short *sector, uint8_t *curr_id);
void ParseLineNodes(Map *map, short *sector, uint8_t *curr_id);
void ParseLineEdges(Map *map, short *sector, uint8_t *curr_id);

void NodeAdd(Map *map, Vector2 position);
void NodeRemove(Map *map, uint8_t id);

void EdgeAdd(Map *map, uint8_t node_a, uint8_t node_b);
void EdgeRemove(Map *map, uint8_t id);
void EdgeRemoveFromNode(Map *map, Node *node, int16_t edge_id);

#endif // !MAP_H_
