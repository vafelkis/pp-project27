#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <time.h>

double get_parking_duration(time_t entry_time, time_t current_time);
int is_parking_expired(time_t expiration_time, time_t current_time);

#endif
