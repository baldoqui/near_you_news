#include "../include/geo.h"

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
  double dlat = (lat2 - lat1) * M_PI / 180.0;
  double dlon = (lon2 - lon1) * M_PI / 180.0;

  lat1 *= M_PI / 180.0;
  lat2 *= M_PI / 180.0;

  double a = sin(dlat / 2) * sin(dlat / 2) +
             cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);

  double c = 2 * atan2(sqrt(a), sqrt(1 - a));

  return EARTH_RADIUS_KM * c;
}
