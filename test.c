#ifndef CLOG_PATH
  #define CLOG_PATH "clog.h"
#endif

#include <inttypes.h>
#include <string.h>
#include CLOG_PATH

int t_stream(void);
int t_prio(void);
int t_null(void);
int t_all(void);

int main(void) {
  int err = t_prio() + t_stream() + t_null() + t_all();

  if (err) {
    clogp(clog_error, CLOG_PRIORITY_ERROR, "FAILURE: %d conditions triggered",
          err);
    return 1;
  }

  clogp(clog_info, CLOG_PRIORITY_INFO, "SUCCESS: All tests passed");
  return 0;
}

int t_prio(void) {
  clogp(clog_debug, CLOG_PRIORITY_ERROR, "FAIL: Should not be visible");
  clogp(clog_error, CLOG_PRIORITY_NONE, "FAIL: Should not be visible");
  return 0;
}

int t_stream(void) {
  FILE * f = fopen("t.txt", "w+");
  if (!f) {
    clog(clog_error, "fopen failed");
    return 1;
  }

  clogf(clog_info, f, "test stdout/stderr exclusion");
  clogfp(clog_warn, f, CLOG_PRIORITY_WARN, "test explicit stream");

  fflush(f);
  rewind(f);

  char buf[256];
  int has_ansi = 0;
  int lines = 0;

  while (fgets(buf, sizeof(buf), f)) {
    lines++;
    if (strchr(buf, '\x1b') != NULL) {
      has_ansi = 1;
    }
  }
  fclose(f);
  remove("t.txt");

  if (has_ansi) {
    clog(clog_error, "FAIL: Stream contains ANSI escape codes");
    return 1;
  }

  if (lines < 2) {
    clog(clog_error, "FAIL: Missing logs in stream");
    return 1;
  }

  return 0;
}

int t_null(void) {
  clog__base(NULL, stderr, CLOG_PRIORITY_INFO, "guard");
  clog__base(clog_info, NULL, CLOG_PRIORITY_INFO, "guard");
  clog__base(clog_info, stderr, CLOG_PRIORITY_INFO, NULL);
  return 0;
}

int t_all(void) {
  clogp(clog_debug, CLOG_PRIORITY_DEBUG, "fmt: %s %d", "debug", 42);
  clogp(clog_info, CLOG_PRIORITY_INFO, "fmt: %s %d", "info", 100);
  clogp(clog_warn, CLOG_PRIORITY_WARN, "fmt: %s %d", "warn", 999);
  clogp(clog_error, CLOG_PRIORITY_ERROR, "fmt: %s %d", "error", 404);
  clog(clog_info, "default prio");
  return 0;
}
