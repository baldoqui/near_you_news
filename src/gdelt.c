#include "../include/gdelt.h"
#include <stdlib.h>

int read_line(FILE *stream, char *buffer, size_t max_size, int line_number) {
  if (fgets(buffer, max_size, stream) == NULL) {
    return 0;
  }

  size_t len = strlen(buffer);

  if (len == MAX_LINE_LENGTH - 1 && buffer[len - 1] != '\n' &&
      buffer[len - 1] != '\r') {
    fprintf(stderr,
            "Fatal error: Line %d exceed the maximum buffer limit (%d "
            "bytes).\n",
            line_number, MAX_LINE_LENGTH);
    return 2;
  }

  return 1;
}

char *get_column(char *line, int target_column) {
  char *p = line;
  int current_column = 0;

  char *column_content = malloc(1024);
  if (!column_content)
    return NULL;

  int i = 0;

  while (*p != '\0') {
    if (*p == '\t') {
      if (current_column == target_column) {
        column_content[i] = '\0';
        return column_content;
      }
      current_column++;
      i = 0;
    } else {
      if (i < 1023) {
        column_content[i] = *p;
        i++;
      }
    }
    p++;
  }

  if (current_column == target_column) {
    column_content[i] = '\0';
    return column_content;
  }

  free(column_content);
  return NULL;
}

GDELTNews *gdelt_parsing(char *line) {
  char *locations_raw = get_column(line, 9);

  printf("%s\n", locations_raw);
}
