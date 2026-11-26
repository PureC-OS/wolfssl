#include <time.h>

long purec_wolf_time(long *timer)
{
    time_t now = time(NULL);
    if (now < 0)
        now = 0;
    if (timer)
        *timer = (long)now;
    return (long)now;
}
