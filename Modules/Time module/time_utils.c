#include "time_utils.h"

double get_parking_duration(time_t entry_time, time_t current_time)
{
    return difftime(current_time, entry_time);
}

int is_parking_expired(time_t expiration_time, time_t current_time)
{
    if(current_time >= expiration_time)
        return 1;
    else
        return 0;
}
