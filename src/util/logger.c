#include <stdarg.h>
#include <stdio.h>

#include "crawlengine/util/logger.h"

static FILE* logger = NULL;

int loggerInit(const char* path) {
	if (path == 0) return -1;
	logger = fopen(path, "wt");
	if (logger == NULL) return -1;
	elog("[LOGGER] ::init successfully\n");
	return 0;
}
void loggerTerminate(void) {
	elog("[ENGINE] ::terminate\n");
	fclose(logger);
}

void elog(const char* fmt, ...) {
	if (!logger) return;
	va_list args;
	va_start(args, fmt);
	vfprintf(logger, fmt, args);
	va_end(args);
	fflush(logger);
}