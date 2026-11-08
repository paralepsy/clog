#ifndef CLOG__H
#define CLOG__H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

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
  #error CLOG__DEF is predefined
#endif

#ifndef CLOG_VERSION
  #define CLOG_VERSION "1.0.0"
#else
  #error CLOG_VERSION is predefined
#endif

typedef void(clogger)(FILE * stream, uint8_t priority, const char * format,
                      va_list args);

CLOG__DEF void clog__base(clogger logger, FILE * stream, uint8_t priority,
                          const char * format, ...) {
  if (priority == CLOG_PRIORITY_NONE || !logger || !stream || !format)
    return;
  va_list args;
  va_start(args, format);
  logger(stream, priority, format, args);
  va_end(args);
}

#define clog(logger, format, ...)                                              \
  clog__base(logger, CLOG_STREAM, CLOG_PRIORITY, format, ##__VA_ARGS__)

#define clogp(logger, priority, format, ...)                                   \
  clog__base(logger, CLOG_STREAM, priority, format, ##__VA_ARGS__)

#define clogf(logger, stream, format, ...)                                     \
  clog__base(logger, stream, CLOG_PRIORITY, format, ##__VA_ARGS__)

#define clogfp(logger, stream, priority, format, ...)                          \
  clog__base(logger, stream, priority, format, ##__VA_ARGS__)

CLOG__DEF void clog__baselogger(FILE * stream, uint8_t priority, uint8_t myprio,
                                const char * format, const char * ansi,
                                const char * level, va_list args,
                                uint8_t spaces) {
  if (priority < myprio)
    return;

  if (getenv("NO_COLOR") || (stream != stdout && stream != stderr))
    fprintf(stream, "[%s]%*s", level, spaces, "");
  else
    fprintf(stream, "\x1b[90m[%s%s\x1b[90m]\x1b[0m%*s", ansi, level, spaces,
            "");

  vfprintf(stream, format, args);
  fputc('\n', stream);
}

CLOG__DEF void clog_debug(FILE * stream, uint8_t priority, const char * format,
                          va_list args) {
  clog__baselogger(stream, priority, CLOG_PRIORITY_DEBUG, format, "\x1b[32m",
                   "debug", args, 1);
}

CLOG__DEF void clog_info(FILE * stream, uint8_t priority, const char * format,
                         va_list args) {
  clog__baselogger(stream, priority, CLOG_PRIORITY_INFO, format, "\x1b[34m",
                   "info", args, 2);
}

CLOG__DEF void clog_warn(FILE * stream, uint8_t priority, const char * format,
                         va_list args) {
  clog__baselogger(stream, priority, CLOG_PRIORITY_WARN, format, "\x1b[33m",
                   "warn", args, 2);
}

CLOG__DEF void clog_error(FILE * stream, uint8_t priority, const char * format,
                          va_list args) {
  clog__baselogger(stream, priority, CLOG_PRIORITY_ERROR, format, "\x1b[31m",
                   "error", args, 1);
}

#endif
