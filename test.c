#ifndef CLOG_PATH
  #define CLOG_PATH "clog.h"
#endif

#include <inttypes.h>

#include CLOG_PATH

int main(void) {
  clogp(clog_debug, CLOG_PRIORITY_DEBUG, "Log that should be visible");
  clogp(clog_error, CLOG_PRIORITY_NONE, "Log that should not be visible");

  FILE * logs = fopen("test.txt", "w+");
  if (!logs) {
    clog(clog_error, "Failed to open test.txt in \"w+\" mode");
    return 1;
  }

  clogf(clog_debug, logs, "Log that should not contain ANSI codes");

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
