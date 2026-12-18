#include <common.h>
#include <stdarg.h>
#include <serial.h>

#ifndef DEBUG_ENABLE_BOOTSTRAP_PRINTF
void printf(const char *fmt, ...)
{
	char buffer[CFG_PBSIZE];
	va_list args;

	va_start(args, fmt);
	vsprintf(buffer, fmt, args);
	va_end(args);

	serial_puts(buffer);
}
#endif
