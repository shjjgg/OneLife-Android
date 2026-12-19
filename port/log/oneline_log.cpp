#include "oneline_log.h"

#ifdef __ANDROID__

#include "minorGems/util/log/AppLog.h"
#include "minorGems/util/log/FileLog.h"
#include "minorGems/util/log/Log.h"

#include <GL/gl.h>

#include <android/log.h>
#include <sys/utsname.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unwind.h>
#include <dlfcn.h>

static char logPath[512] = {0};

namespace {

int levelToPrio(int level) {
    if (level == Log::CRITICAL_ERROR_LEVEL) return ANDROID_LOG_FATAL;
    if (level == Log::ERROR_LEVEL)          return ANDROID_LOG_ERROR;
    if (level == Log::WARNING_LEVEL)       return ANDROID_LOG_WARN;
    if (level == Log::INFO_LEVEL)           return ANDROID_LOG_INFO;
    return ANDROID_LOG_DEBUG;
}

/* FileLog that mirrors every flushed message to the Android logcat buffer. */
class AndroidFileLog : public FileLog {
public:
    explicit AndroidFileLog(const char *fileName)
        : FileLog(fileName) {}

    void logStringV(const char *inLoggerName, int inLevel,
                    const char *inFormatString, va_list inArgList) override {
        FileLog::logStringV(inLoggerName, inLevel, inFormatString, inArgList);

        va_list copy;
        va_copy(copy, inArgList);
        __android_log_vprint(levelToPrio(inLevel), "OneLife",
                             inFormatString, copy);
        va_end(copy);
    }
};

const char *glErrorName(GLenum err) {
    switch (err) {
        case GL_NO_ERROR:          return "GL_NO_ERROR";
        case GL_INVALID_ENUM:      return "GL_INVALID_ENUM";
        case GL_INVALID_VALUE:     return "GL_INVALID_VALUE";
        case GL_INVALID_OPERATION: return "GL_INVALID_OPERATION";
        case GL_STACK_OVERFLOW:    return "GL_STACK_OVERFLOW";
        case GL_STACK_UNDERFLOW:   return "GL_STACK_UNDERFLOW";
        case GL_OUT_OF_MEMORY:     return "GL_OUT_OF_MEMORY";
        default:                   return "GL_UNKNOWN_ERROR";
    }
}

/* Async-signal-safe append to the durable log. */
void crashWrite(const char *msg, size_t len) {
    int fd = open(logPath, O_WRONLY | O_APPEND | O_CREAT, 0600);
    if (fd >= 0) {
        (void)write(fd, msg, len);
        close(fd);
    }
    __android_log_write(ANDROID_LOG_FATAL, "OneLife", msg);
}

/* Collector for the libunwind trace. */
struct UnwindState {
    void **frames;
    int capacity;
    int count;
};

static _Unwind_Reason_Code unwindTrace(_Unwind_Context *ctx, void *arg) {
    UnwindState *s = (UnwindState *)arg;
    if (s->count < s->capacity) {
        s->frames[s->count++] = (void *)_Unwind_GetIP(ctx);
    }
    return _URC_NO_REASON;
}

/* Capture a stack trace and resolve each frame to nearest symbol + offset. */
void crashBacktrace(void) {
    void *frames[32];
    UnwindState state = { frames, 32, 0 };
    _Unwind_Backtrace(unwindTrace, &state);

    for (int i = 0; i < state.count; ++i) {
        Dl_info info;
        char line[256];
        if (dladdr(frames[i], &info) && info.dli_fname != NULL) {
            long off = (long)((char *)frames[i] - (char *)info.dli_fbase);
            const char *sym = info.dli_sname ? info.dli_sname : "?";
            snprintf(line, sizeof(line), "  #%02d %s %s+0x%lx\n",
                     i, info.dli_fname, sym, off);
        } else {
            snprintf(line, sizeof(line), "  #%02d %p\n", i, frames[i]);
        }
        crashWrite(line, strlen(line));
    }
}

void crashHandler(int sig, siginfo_t *info, void * /*context*/) {
    char buf[256];
    int n = snprintf(buf, sizeof(buf),
                     "\n=== CRASH signal=%d (si_addr=%p) ===\n",
                     sig, info ? info->si_addr : NULL);
    if (n > 0) {
        crashWrite(buf, (size_t)n);
    }
    crashBacktrace();
    signal(sig, SIG_DFL);
    raise(sig);
}

}  // namespace

void onelog_init(const char *logDir) {
    if (logDir != NULL && logDir[0] != '\0') {
        mkdir(logDir, 0771);
        snprintf(logPath, sizeof(logPath), "%s/game.log", logDir);
    } else {
        snprintf(logPath, sizeof(logPath), "game.log");
    }

    AppLog::setLog(new AndroidFileLog(logPath));
    AppLog::setLoggingLevel(Log::DETAIL_LEVEL);

    struct utsname sys;
    char release[128] = "?";
    char machine[128] = "?";
    if (uname(&sys) == 0) {
        snprintf(release, sizeof(release), "%s", sys.release);
        snprintf(machine, sizeof(machine), "%s", sys.machine);
    }

    AppLog::infoF("=== OneLife Android client starting ===");
    AppLog::infoF("kernel: %s arch: %s", release, machine);
    AppLog::infoF("log file: %s", logPath);
}

const char *onelog_path(void) {
    return logPath;
}

void onelog_info(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    AppLog::infoF("%s", buf);
}

void onelog_gl_info(void) {
    const GLubyte *vendor    = glGetString(GL_VENDOR);
    const GLubyte *renderer  = glGetString(GL_RENDERER);
    const GLubyte *version   = glGetString(GL_VERSION);
    const GLubyte *extensions= glGetString(GL_EXTENSIONS);

    if (vendor == NULL || renderer == NULL) {
        AppLog::warning("GL context not current; GL info unavailable");
        return;
    }

    AppLog::infoF("GL vendor:    %s", (const char *)vendor);
    AppLog::infoF("GL renderer:  %s", (const char *)renderer);
    AppLog::infoF("GL version:    %s", (const char *)version);
    if (extensions != NULL) {
        AppLog::detailF("GL extensions: %s", (const char *)extensions);
    }
}

void onelog_gl_error(const char *tag) {
    GLenum err = glGetError();
    int count = 0;
    while (err != GL_NO_ERROR && count < 8) {
        AppLog::errorF("%s: GL error 0x%04X (%s)",
                       tag ? tag : "GL", err, glErrorName(err));
        err = glGetError();
        ++count;
    }
}

void onelog_install_crash_handler(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = crashHandler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);

    const int sigs[] = { SIGSEGV, SIGABRT, SIGBUS, SIGFPE, SIGILL, SIGSTKFLT };
    for (size_t i = 0; i < sizeof(sigs) / sizeof(sigs[0]); ++i) {
        sigaction(sigs[i], &sa, NULL);
    }
}

#endif /* __ANDROID__ */
