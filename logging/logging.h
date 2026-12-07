#ifndef R_LOGGING_H_
#define R_LOGGING_H_

#include <stdio.h>
#include <stdbool.h>

typedef enum RLogLevel {
    R_LOGLEVEL_VERBOSE,
    R_LOGLEVEL_DEBUG,
    R_LOGLEVEL_INFO,
    R_LOGLEVEL_WARN,
    R_LOGLEVEL_ERR,
    R_LOGLEVEL_COUNT
} RLogLevel;

#define LA_LOG_LENGTH 1024

#ifdef R_LOG_EVERYTHING
#   ifdef R_LOG_THRESHOLD
#       undef R_LOG_THRESHOLD
#   endif
#   define R_LOG_THRESHOLD R_LOGLEVEL_VERBOSE
#else
#   ifndef R_LOG_THRESHOLD
#       define R_LOG_THRESHOLD R_LOGLEVEL_ERR
#   endif
#endif

#define R_Log(level, ...) do { \
    char msg[LA_LOG_LENGTH];   \
    sprintf(msg, __VA_ARGS__); \
    R_LogRaw(level, msg);      \
} while (0)

void R_LogRaw(RLogLevel level, char* message);
void R_ChangeLogStream(FILE *stream, bool isTerminal);
void R_ChangeLogLevel(RLogLevel level);

#endif // R_LOGGING_H_