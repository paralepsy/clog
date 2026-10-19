#ifndef CLOG__H
#define CLOG__H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifndef CLOG_PRIORITY_NONE
  #define CLOG_PRIORITY_NONE 0
#else
  #error CLOG_PRIORITY_NONE is already defined
#endif

#ifndef CLOG_PRIORITY_DEBUG
  #define CLOG_PRIORITY_DEBUG 4
#endif

#ifndef CLOG_PRIORITY_INFO
  #define CLOG_PRIORITY_INFO 3
#endif

#ifndef CLOG_PRIORITY_WARN
  #define CLOG_PRIORITY_WARN 2
#endif

#ifndef CLOG_PRIORITY_ERROR
  #define CLOG_PRIORITY_ERROR 1
#endif

#ifndef CLOG_STREAM
  #define CLOG_STREAM stderr
#endif

#ifndef CLOG_PRIORITY
  #define CLOG_PRIORITY 255
#endif

#ifndef CLOG__DEF
  #define CLOG__DEF static inline
#else
  #error CLOG__DEF is already defined
#endif

typedef void(clogger)(FILE * stream, uint8_t priority, const char * format,
                      va_list args);

CLOG__DEF void clog(clogger logger, const char * format, ...) {
  if (!logger || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(CLOG_STREAM, CLOG_PRIORITY, format, args);
  va_end(args);
}

CLOG__DEF void clogf(clogger logger, FILE * stream, const char * format, ...) {
  if (!logger || !stream || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(stream, CLOG_PRIORITY, format, args);
  va_end(args);
}

CLOG__DEF void clogp(clogger logger, uint8_t priority, const char * format,
                     ...) {
  if (!logger || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(CLOG_STREAM, priority, format, args);
  va_end(args);
}

CLOG__DEF void clogfp(clogger logger, FILE * stream, uint8_t priority,
                      const char * format, ...) {
  if (!logger || !stream || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(stream, priority, format, args);
  va_end(args);
}

CLOG__DEF void clog__boilerplate(FILE * stream, const char * format,
                                 const char * header, va_list args) {
  time_t t = time(NULL);
  struct tm * tm = localtime(&t);
  char timestamp[20];
  strftime(timestamp, sizeof(timestamp), "%F %T", tm);

  fprintf(stream, header, timestamp);
  vfprintf(stream, format, args);
  fputc('\n', stream);
}

CLOG__DEF void clog_debug(FILE * stream, uint8_t priority, const char * format,
                          va_list args) {
  if (priority < CLOG_PRIORITY_DEBUG)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clog__boilerplate(stream, format, "[debug %s] ", args);
  else
    clog__boilerplate(stream, format,
                      "\x1b[90m[\x1b[32mdebug\x1b[90m %s]\x1b[0m ", args);
}

CLOG__DEF void clog_info(FILE * stream, uint8_t priority, const char * format,
                         va_list args) {
  if (priority < CLOG_PRIORITY_INFO)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clog__boilerplate(stream, format, "[info %s] ", args);
  else
    clog__boilerplate(stream, format,
                      "\x1b[90m[\x1b[34minfo\x1b[90m %s]\x1b[0m ", args);
}

CLOG__DEF void clog_warn(FILE * stream, uint8_t priority, const char * format,
                         va_list args) {
  if (priority < CLOG_PRIORITY_WARN)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clog__boilerplate(stream, format, "[warn %s] ", args);
  else
    clog__boilerplate(stream, format,
                      "\x1b[90m[\x1b[33mwarn\x1b[90m %s]\x1b[0m ", args);
}

CLOG__DEF void clog_error(FILE * stream, uint8_t priority, const char * format,
                          va_list args) {
  if (priority < CLOG_PRIORITY_ERROR)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clog__boilerplate(stream, format, "[error %s] ", args);
  else
    clog__boilerplate(stream, format,
                      "\x1b[90m[\x1b[31merror\x1b[90m %s]\x1b[0m ", args);
}

#endif
