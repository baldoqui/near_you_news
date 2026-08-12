#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_line(FILE *stream, char *buffer, size_t max_size, int line_number);
char *get_column(char *line, int target_column);

#endif
