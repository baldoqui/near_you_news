#include "../include/gdelt.h"

int main() {
  char buffer[MAX_LINE_LENGTH];
  int line_number = 0;

  while (1) {
    line_number++;

    read_line(stdin, buffer, MAX_LINE_LENGTH, line_number);
    gdelt_parsing(buffer);
  }

  return 0;
}
