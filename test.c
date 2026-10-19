#ifndef CLOG_PATH
  #define CLOG_PATH "clog.h"
#endif

#include <inttypes.h>

#include CLOG_PATH

int main(void) {
  for (uint8_t i = 0; i < 255; i++)
    clogp(clog_debug, CLOG_PRIORITY_DEBUG,
          "Log #%" PRIu8 " that should be visible", i);

  for (uint8_t i = 0; i < 255; i++)
    clogp(clog_debug, CLOG_PRIORITY_INFO,
          "Log #%" PRIu8 " that should not be visible");

  FILE * logs = fopen("test.txt", "w+");
  if (!logs) {
    clog(clog_error, "Failed to open test.txt in \"w+\" mode");
    return 1;
  }

  for (uint8_t i = 0; i < 255; i++)
    clogf(clog_debug, logs,
          "Log #%" PRIu8 " that should not contain ANSI codes", i);

  fflush(logs);
  rewind(logs);

  for (int c = 0; c != EOF; c = fgetc(logs))
    if (c == '\x1b') {
      clog(clog_error, "Logs written to a file which was not stdout or stderr "
                       "contain ANSI codes");
      return 1;
    }

  return 0;
}
