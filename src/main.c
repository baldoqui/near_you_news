#include "../include/gdelt.h"
#include "../include/geo.h"

void insert_near_news(GDELTNews *near_news[], int *size, GDELTNews *news) {
  if (*size < 50) {
    near_news[*size] = news;
    (*size)++;
  } else if (news->distance >= near_news[*size - 1]->distance) {
    return;
  } else {
    near_news[*size - 1] = news;
  }

  int i = *size - 1;

  while (i > 0 && near_news[i]->distance < near_news[i - 1]->distance) {
    GDELTNews *tmp = near_news[i];
    near_news[i] = near_news[i - 1];
    near_news[i - 1] = tmp;
    i--;
  }
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <latitude> <longitude>\n", argv[0]);
    return 1;
  }

  double latitude = atof(argv[1]);
  double longitude = atof(argv[2]);

  GDELTNews *near_news[50];
  int near_news_size = 0;

  char buffer[MAX_LINE_LENGTH];
  int line_number = 0;

  while (line_number < 100) {
    line_number++;

    read_line(stdin, buffer, MAX_LINE_LENGTH, line_number);
    GDELTNews *parsed_news = gdelt_parsing(buffer);

    double min_dist = 999999;

    for (int j = 0; j < parsed_news->locations_size; j++) {
      double distance = haversine_distance(latitude, longitude,
                                           parsed_news->locations[j].latitude,
                                           parsed_news->locations[j].longitude);

      min_dist = fmin(distance, min_dist);
    }

    parsed_news->distance = min_dist;
    insert_near_news(near_news, &near_news_size, parsed_news);
  }

  for (int i = 0; i < near_news_size; i++) {
    printf("%f km, url: %s\n", near_news[i]->distance, near_news[i]->url);
  }

  return 0;
}
