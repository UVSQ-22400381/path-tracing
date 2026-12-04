#ifndef LOGGER_N
#define LOGGER_N

void debug_log(const char* format, ...);

#ifdef DEBUG
	#define LOG(FMT, ...) debug_log(FMT, ##__VA_ARGS__)
#else
	#define LOG(FMT, ...) ((void)0)
#endif

#endif
