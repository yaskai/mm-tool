#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "raylib.h"
#include "include/raygui.h"
#include "map.h"

ParseLineFn parse_line_fns[2] = {};

void MapInit(Map *map) {
	map->selected_node = -1;

	// Load background textures
	puts("Loading backgrounds...");
	map->bg_list = LoadDirectoryFiles("resources/render");
	for(uint8_t i = 0; i < map->bg_list.count; i++) {
		map->backgrounds[i] = LoadTexture(map->bg_list.paths[i]);
		printf("Loading backgroud[%d]: %s\n", i, map->bg_list.paths[i]);
	}
}

void MapUpdate(Map *map) {
	for(uint8_t i = 0; i < map->node_count; i++) {
		Node *node = &map->nodes[i];
	}

	for(uint8_t i = 0; i < map->edge_count; i++) {
	}

	if(IsKeyPressed(KEY_W))
		MapWrite(map, "test.bvg");

	if(IsKeyPressed(KEY_O))
		MapRead(map, "test.bvg");
}

void MapDraw(Map *map) {
	for(int i = 0; i < (32 * 32); i++) {
		int c = i % 32;
		int r = i / 32;

		Rectangle box = (Rectangle){c * 1024, r * 1024, 1024, 1024};
		if(!CheckCollisionRecs(box, *map->cam_rec)) continue; 

		DrawRectangleLinesEx(box, 4, GRAY);
	}

	for(uint8_t i = 0; i < map->edge_count; i++) {
		Edge *edge = &map->edges[i];

		Node *nodes[2] = { &map->nodes[edge->nodes[0]], &map->nodes[edge->nodes[1]] };
		if(!(edge->nodes[0] > -1 && edge->nodes[1] > -1)) continue;

		DrawLineEx(nodes[0]->position, nodes[1]->position, 20.0f, RAYWHITE);
	}

	for(uint8_t i = 0; i < map->node_count; i++) {
		if(!CheckCollisionCircleRec(map->nodes[i].position, 128, *map->cam_rec)) continue;	
		DrawCircleV(map->nodes[i].position, 128, RAYWHITE);
		DrawCircleV(map->nodes[i].position, 100, BLACK);
	}

	for(uint8_t i = 0; i < map->node_count; i++) {
		if(!CheckCollisionCircleRec(map->nodes[i].position, 128, *map->cam_rec)) continue;	
		Node *node = &map->nodes[i];

		DrawText(map->nodes[i].label, map->nodes[i].position.x - 64, map->nodes[i].position.y + 140, 64, RAYWHITE);
	}
}

void MapClose(Map *map) {
	// Unload background textures
	puts("Unloading backgrounds...");
	for(uint8_t i = 0; i < map->bg_list.count; i++) {
		UnloadTexture(map->backgrounds[i]);
		printf("Unloading background[%d]: %s\n", i, map->bg_list.paths[i]);
	}
}

void MapRead(Map *map, char *file_path) {
	FILE *pF = fopen(file_path, "r");	
	if(!pF) {
		printf("ERROR: Could not load file: %s\n", file_path);
		return;
	}

	map->node_count = 0; 
	map->edge_count = 0;

	memset(map->nodes, 0, sizeof(map->nodes));
	memset(map->edges, 0, sizeof(map->edges));

	char line[128];
	short section = -1;

	Node *curr_node = NULL;
	Edge *curr_edge = NULL;

	Node nodes[255] = {0};
	Edge edges[255] = {0};

	while(fgets(line, sizeof(line), pF)) {
		char *eq = strchr(line, '=');
		if(!eq) {
			// Set section
			if(line[0] == '[') 
				section++;
			/*
			else if(line[0] == '_') {
				// Set node edge reference indices
				unsigned char e;
				sscanf(line, "_%hhu", &e);
				curr_node->edges[curr_node->edge_count++] = e;
			}
			*/

			continue;
		}

		*eq = '\0';
		char *key = line;
		char *val = eq + 1;

		if(section == 0) {
			if(strcmp(key, "count") == 0) {
				sscanf(val, "%hhu", &map->node_count);
				continue;
			}

			// Get id, set current node pointer
			if(strcmp(key, "id") == 0) {
				unsigned char id;
				sscanf(val, "%hhu", &id); 

				nodes[id].id = id;
				curr_node = &nodes[id];

				continue;
			}

			// Copy label  
			if(strcmp(key, "label") == 0) { 
				memcpy(curr_node->label, val, sizeof(curr_node->label));
				continue;
			}

			// Get editor position
			if(strcmp(key, "pos") == 0) {
				sscanf(val, "{%f, %f}", &curr_node->position.x, &curr_node->position.y);			
				continue;
			}

			// Get background index
			if(strcmp(key, "background_id") == 0) {
				char bg_id;
				sscanf(val, "%hhu", &bg_id);
				curr_node->bg_id = bg_id;	
				continue;
			}
		
			// Set edge reference indices
			if(strcmp(key, "e") == 0) {
				unsigned char e;
				sscanf(val, "%hhu", &e);
				curr_node->edges[curr_node->edge_count++] = e;
				continue;
			}
			
		} else if(section == 1) {
			if(strcmp(key, "count") == 0) {
				sscanf(val, "%hhu", &map->edge_count);
				continue;
			}

			// Get id set current edge pointer
			if(strcmp(key, "id") == 0) {
				unsigned char id;
				sscanf(val, "%hhu", &id); 

				curr_edge = &edges[id];
				continue;
			}

			if(strcmp(key, "node_id_a") == 0) {
				unsigned char n;
				sscanf(val, "%hhu", &n);
				curr_edge->nodes[0] = n;
				continue;
			}

			if(strcmp(key, "node_id_b") == 0) {
				unsigned char n;
				sscanf(val, "%hhu", &n);
				curr_edge->nodes[1] = n;
				continue;
			}

			if(strcmp(key, "pos_a") == 0) { 
				sscanf(val, "{%f, %f}", &curr_edge->points[0].x, &curr_edge->points[0].y);
				continue;
			}

			if(strcmp(key, "pos_b") == 0) {
				sscanf(val, "{%f, %f}", &curr_edge->points[1].x, &curr_edge->points[1].y);
				continue;
			}
		}
	}

	// Copy structs
	memcpy(map->nodes, nodes, sizeof(nodes));
	memcpy(map->edges, edges, sizeof(edges));

	// Close file
	fclose(pF);
}

void MapWrite(Map *map, char *file_path) {
	FILE *pF = fopen(file_path, "w");
	if(!pF) {
		printf("ERROR: Could not write to file: %s\n", file_path);
		return;
	}

	fputs("[nodes]\n", pF);
	fprintf(pF, "count=%d\n", map->node_count);
	fputs("--------------\n", pF);

	for(uint8_t i = 0; i < map->node_count; i++) {
		Node *node = &map->nodes[i];

		char label_out[sizeof(node->label)-1];
		memcpy(label_out, node->label, sizeof(label_out));
		
		fprintf(pF, "\nid=%d\n", i);
		fprintf(pF, "label=%s\n", node->label);
		fprintf(pF, "pos={%f, %f}\n", node->position.x, node->position.y);
		fprintf(pF, "background_id=%d\n", node->bg_id);

		for(uint8_t n = 0; n < map->nodes[i].edge_count; n++)
			fprintf(pF, "e=%d\n", node->edges[n]);
	}

	fputs("\n[edges]\n", pF);
	fprintf(pF, "count=%d\n", map->edge_count);
	fputs("--------------\n", pF);

	for(uint8_t i = 0; i < map->edge_count; i++) {
		Edge *edge = &map->edges[i];

		fprintf(pF, "\nid=%d\n", i);

		fprintf(pF, "node_id_a=%d\n", edge->nodes[0]);
		fprintf(pF, "pos_a={%f, %f}\n", edge->points[0].x, edge->points[0].y);

		fprintf(pF, "node_id_b=%d\n", edge->nodes[1]);
		fprintf(pF, "pos_b={%f, %f}\n", edge->points[1].x, edge->points[1].y); 
	}

	fclose(pF);
}

void NodeAdd(Map *map, Vector2 position) {
	Node *node = &map->nodes[map->node_count];

	node->flags = (NODE_ACTIVE);
	node->bg_id = -1;

	node->position = position;

	for(uint8_t i = 0; i < 8; i++)
		node->edges[i] = -1;

	node->id = map->node_count++;

	memset(node->label, 0, sizeof(node->label));
	sprintf(node->label, "room%d", node->id);
}

void NodeRemove(Map *map, uint8_t id) {
	if(map->node_count == 0) {
		return;
	}

	// Remove connected edges
	for(uint8_t i = map->edge_count - 1; i > 1; i--) {
		if(map->edges[i].nodes[0] == id || map->edges[i].nodes[1] == id)
			EdgeRemove(map, i);
	}

	// Pop node from stack
	for(uint8_t i = id; i < map->node_count; i++) {
		map->nodes[i] = map->nodes[i + 1];	// Move node down stack
		map->nodes[i].id = i;				// Update node id when moved
	}

	map->node_count--;

	// Update edge references
	for(uint8_t i = 0; i < map->edge_count; i++) {
		for(uint8_t n = 0; n < 2; n++) { 
			if(map->edges[i].nodes[n] > id)
				map->edges[i].nodes[n]--;
		}
	}
}

void EdgeAdd(Map *map, uint8_t node_a, uint8_t node_b) {
	Edge *edge = &map->edges[map->edge_count];

	edge->nodes[0] = node_a;
	edge->nodes[1] = node_b;
	
	for(uint8_t i = 0; i < 2; i++) 
		edge->points[i] = (Vector2){800/2.0f, 600/2.0f};

	Node *nodes[] = { &map->nodes[node_a], &map->nodes[node_b] };

	for(uint8_t i = 0; i < 2; i++) {
		nodes[i]->edges[nodes[i]->edge_count++] = map->edge_count;
	}

	map->selected_node = node_b;
	map->edge_count++;
}

void EdgeRemove(Map *map, uint8_t id) {
	if(map->edge_count == 0) return;

	Edge *edge = &map->edges[id];	

	// Remove edge from connected nodes
	for(uint8_t i = 0; i < 2; i++) 
		EdgeRemoveFromNode(map, &map->nodes[edge->nodes[i]], id);

	// Pop edge from stack
	for(uint8_t i = id; i < map->edge_count; i++)
		map->edges[i] = map->edges[i + 1];

	map->edge_count--;

	// Upate references on all nodes
	for(uint8_t i = 0; i < map->node_count - 1; i++) {
		for(uint8_t n = 0; n < map->nodes[i].edge_count; n++) {
			if(map->nodes[i].edges[n] > id) 
				map->nodes[i].edges[n]--;
		}
	}
}

void EdgeRemoveFromNode(Map *map, Node *node, int16_t edge_id) {
	// Find edge id in node
	int16_t id = -1;
	for(uint8_t i = 0; i < node->edge_count; i++) {
		if(node->edges[i] == edge_id) {
			id = i;
			break;
		}
	}

	// If found, pop from array 
	if(id > -1) {
		for(uint8_t i = id; i < node->edge_count - 1; i++)
			node->edges[i] = node->edges[i + 1];

		node->edge_count--;
	}
}

