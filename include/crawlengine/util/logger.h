#ifndef CRAWL_ENGINE_LOGGER_H
#define CRAWL_ENGINE_LOGGER_H


int loggerInit(const char* path);
void loggerTerminate(void);
void elog(const char* fmt, ...);

#endif /* CRAWL_ENGINE_LOGGER_H */