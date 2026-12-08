#include "logger.h"
#include <stdarg.h>
#include <stdio.h>

__attribute__((format(printf, 1, 2)))
void debug_log(const char* format, ...) {
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
}

__attribute__((format(printf, 1, 2)))
void msg_log(const char* format, ...) {
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
}
