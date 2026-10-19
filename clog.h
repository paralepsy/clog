#ifndef CLOG_H
#define CLOG_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

#ifndef CLOG_DEF
  #define CLOG_DEF static inline
#else
  #error CLOG_DEF is already defined
#endif

typedef void(clogger)(FILE * stream, uint8_t priority, const char * format,
                      va_list args);

CLOG_DEF void clog(clogger logger, const char * format, ...) {
  if (!logger || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(CLOG_STREAM, CLOG_PRIORITY, format, args);
  va_end(args);
}

CLOG_DEF void clogf(clogger logger, FILE * stream, const char * format, ...) {
  if (!logger || !stream || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(stream, CLOG_PRIORITY, format, args);
  va_end(args);
}

CLOG_DEF void clogp(clogger logger, uint8_t priority, const char * format,
                    ...) {
  if (!logger || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(CLOG_STREAM, priority, format, args);
  va_end(args);
}

CLOG_DEF void clogfp(clogger logger, FILE * stream, uint8_t priority,
                     const char * format, ...) {
  if (!logger || !stream || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(stream, priority, format, args);
  va_end(args);
}

CLOG_DEF void clogger_boilerplate(FILE * stream, const char * format,
                                  const char * bts, const char * ats,
                                  va_list args) {
  time_t t = time(NULL);
  struct tm * tm = localtime(&t);
  char timestamp[20];
  strftime(timestamp, sizeof(timestamp), "%F %T", tm);

  fprintf(stream, "%s%s%s ", bts, timestamp, ats);
  vfprintf(stream, format, args);
  fputc('\n', stream);
}

CLOG_DEF void clogger_debug(FILE * stream, uint8_t priority,
                            const char * format, va_list args) {
  if (priority < CLOG_PRIORITY_DEBUG)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clogger_boilerplate(stream, format, "[\x1b[32mDEBUG\x1b[0m ", "]", args);
  else
    clogger_boilerplate(stream, format, "[DEBUG ", "]", args);
}

CLOG_DEF void clogger_info(FILE * stream, uint8_t priority,
                           const char * format, va_list args) {
  if (priority < CLOG_PRIORITY_INFO)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clogger_boilerplate(stream, format, "[INFO ", "]", args);
  else
    clogger_boilerplate(stream, format, "[\x1b[34mINFO\x1b[0m ", "]", args);
}

CLOG_DEF void clogger_warn(FILE * stream, uint8_t priority,
                           const char * format, va_list args) {
  if (priority < CLOG_PRIORITY_WARN)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clogger_boilerplate(stream, format, "[WARN ", "]", args);
  else
    clogger_boilerplate(stream, format, "[\x1b[33mWARN\x1b[0m ", "]", args);
}

CLOG_DEF void clogger_error(FILE * stream, uint8_t priority,
                            const char * format, va_list args) {
  if (priority < CLOG_PRIORITY_ERROR)
    return;

  if (getenv("NO_COLOR") || (stream != stderr && stream != stdout))
    clogger_boilerplate(stream, format, "[ERROR ", "]", args);
  else
    clogger_boilerplate(stream, format, "[\x1b[31mERROR\x1b[0m ", "]", args);
}

#endif
