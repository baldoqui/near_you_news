#include "../include/gdelt.h"

Location location_parsing(char *location) {
  Location loc = {0};

  int matched = sscanf(location, "%d#%255[^#]#%7[^#]#%15[^#]#%lf#%lf#%63s",
                       &loc.type, loc.fullname, loc.country_code, loc.adm1_code,
                       &loc.latitude, &loc.longitude, loc.feature_id);

  (void)matched;

  return loc;
}

void locations_parsing(char *locations, GDELTNews *gdelt_news) {
  Location *locs = malloc(sizeof(Location) * 20);
  int i = 0;

  char *entry;
  char *saveptr;

  for (entry = strtok_r(locations, ";", &saveptr); entry != NULL;
       entry = strtok_r(NULL, ";", &saveptr)) {

    Location loc = location_parsing(entry);

    locs[i] = loc;
    i++;
  }

  gdelt_news->locations_size = i;
  gdelt_news->locations = locs;
}

GDELTNews *gdelt_parsing(char *line) {
  GDELTNews *gdelt_news = malloc(sizeof(GDELTNews));

  char *news_id = get_column(line, 0);
  gdelt_news->id = news_id;

  char *news_url = get_column(line, 4);
  gdelt_news->url = news_url;

  char *location_str = get_column(line, 9);
  locations_parsing(location_str, gdelt_news);

  return gdelt_news;
}
