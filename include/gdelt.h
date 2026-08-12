#ifndef GDELT_H
#define GDELT_H

#define _POSIX_C_SOURCE 200112L
#define MAX_LINE_LENGTH 65536

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/csv.h"

typedef struct {
  int type;
  char fullname[256];
  char country_code[8];
  char adm1_code[16];
  double latitude;
  double longitude;
  char feature_id[64];
} Location;

typedef struct {
  char *id;
  char *url;
  Location *locations;
  int locations_size;
  double distance;
} GDELTNews;

GDELTNews *gdelt_parsing(char *line);

#endif
