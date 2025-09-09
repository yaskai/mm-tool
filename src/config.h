#include <stdint.h>

#ifndef CONFIG_H_
#define CONFIG_H_

#define COMMENT_MARKER 	'#'
#define FLAG_MARKER 	'_'

typedef struct {
	unsigned int window_w, window_h;
	unsigned int refresh_rate;
} Config;

uint8_t ConfigRead(Config *conf, char *file_path);
void ConfigParseLine(Config *conf, char *line);

#endif // !CONFIG_H_
