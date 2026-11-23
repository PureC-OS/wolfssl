#include <stdint.h>

struct purec_time_info {
    int64_t unix_seconds;
    uint32_t millis;
    int32_t tz_minutes;
    uint64_t uptime_ms;
    uint32_t source;
    uint32_t reserved;
};

long purec_wolf_time(long *timer)
{
    struct purec_time_info info = {0, 0, 0, 0, 0, 0};
    int64_t result;
    __asm__ volatile("syscall"
                     : "=a"(result)
                     : "a"((uint64_t)319), "D"((uint64_t)(uintptr_t)&info),
                       "S"((uint64_t)0), "d"((uint64_t)0)
                     : "rcx", "r11", "memory");
    long now = result < 0 ? 0 : (long)info.unix_seconds;
    if (timer)
        *timer = now;
    return now;
}
