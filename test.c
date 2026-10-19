#ifndef CLOG_PATH
  #define CLOG_PATH "clog.h"
#endif

#include <inttypes.h>

#include CLOG_PATH

int main(void) {
  uint8_t priority = CLOG_PRIORITY_INFO;
  clogp(clog_debug, priority, "This should not be visible");
  clogp(clog_info, priority, "This should be visible");

  FILE * logs = fopen("test.txt", "w");
  if (!logs) {
    clog(clog_error, "Failed to open test.txt in \"w\" mode");
    return 1;
  }

  for (uint8_t i = 0; i < 255; i++)
    clogf(clog_warn, logs, "Log #%" PRIu8 " that should not contain ANSI codes",
          i);

  return 0;
}
