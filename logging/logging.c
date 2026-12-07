#include "logging.h"

#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#define ASCII_ESC(x) "\x1b[" x "m"
#define ASCII_RESET ASCII_ESC("0")

static const char *logLevelStrings[R_LOGLEVEL_COUNT] = {
    "DEBUG" ASCII_RESET ASCII_ESC("36") "++",
    "DEBUG",
    "INFO",
    "WARN",
    "ERROR",
};

static const char *logLevelColours[R_LOGLEVEL_COUNT] = {
    ASCII_ESC("1;36"), // Bold, Cyan
    ASCII_ESC("1;36"), // Bold, Cyan
    ASCII_ESC("1;37"), // Bold, White
    ASCII_ESC("1;33"), // Bold, Yellow
    ASCII_ESC("1;31"), // Bold, Red
};

typedef struct RLogContext {
    FILE *stream;
    RLogLevel minimumLevel;

    bool stripColour;
} RLogContext;

static RLogContext context = {
    .stream = NULL,
    .minimumLevel = R_LOG_THRESHOLD,

#ifdef R_LOG_NO_COLOUR
    .stripColour = true,
#else
    .stripColour = false,
#endif

};

static void PrintTime() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    char buffer[256];
    strftime(buffer, sizeof(buffer), "%F %T", t);

    if (!context.stripColour) {
        fprintf(context.stream, "%s", ASCII_ESC("2"));
    } else {
        fprintf(context.stream, "[");
    }

    fprintf(context.stream, "%s", buffer);
    
    if (!context.stripColour) {
        fprintf(context.stream, "%s", ASCII_RESET);
    } else {
        fprintf(context.stream, "]");
    }
}

static void PrintLevel(RLogLevel level) {
    if (!context.stripColour) {
        fprintf(context.stream, "%s", logLevelColours[level]);
    }
    
    // If we're stripping the colour, override the VERBOSE string as it contains extra colour information in it
    const char *logLevelString = level == R_LOGLEVEL_VERBOSE && context.stripColour
                                    ? "DEBUG++" 
                                    : logLevelStrings[level]; 
    fprintf(context.stream, "%s", logLevelString);
    
    if (!context.stripColour) {
        fprintf(context.stream, "%s", ASCII_RESET);
    }
}

void R_LogRaw(RLogLevel level, char* message) {
    if (context.stream == NULL) {
        context.stream = stderr;
    }
    
    if (level < context.minimumLevel) {
        return;
    }
    
    PrintTime();
    fprintf(context.stream, " ");
    PrintLevel(level);
    fprintf(context.stream, ": ");
    fprintf(context.stream, "%s", message);
    fprintf(context.stream, "\n");
}

void R_ChangeLogStream(FILE *stream, bool isTerminal) {
    context.stream = stream;
    context.stripColour = !isTerminal;
}

void R_ChangeLogLevel(RLogLevel level) {
    context.minimumLevel = level;
}