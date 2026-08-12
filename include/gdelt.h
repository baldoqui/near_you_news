#ifndef GDELT

#define MAX_LINE_LENGTH 65536

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char nome[128];
  char pais[8];
  double latitude;
  double longitude;
} Location;

typedef struct {
  int id;
  char url[512];
  Location locations[20];
  int location_entries;
} GDELTNews;

int read_line(FILE *stream, char *buffer, size_t max_size, int line_number);

GDELTNews *gdelt_parsing(char *line);

#endif
