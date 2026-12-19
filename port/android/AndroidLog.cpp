#include "AndroidLog.h"

#ifdef __ANDROID__

#include "AndroidFiles.h"
#include "minorGems/util/log/AppLog.h"
#include "minorGems/util/log/FileLog.h"
#include "minorGems/util/log/Log.h"

#include <android/log.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static char logPath[512] = {0};

namespace {

int levelToPrio(int level) {
    if (level == Log::CRITICAL_ERROR_LEVEL) return ANDROID_LOG_FATAL;
    if (level == Log::ERROR_LEVEL)          return ANDROID_LOG_ERROR;
    if (level == Log::WARNING_LEVEL)       return ANDROID_LOG_WARN;
    if (level == Log::INFO_LEVEL)           return ANDROID_LOG_INFO;
    return ANDROID_LOG_DEBUG;
}

/* FileLog that mirrors every flushed message to the Android logcat buffer.
 * The file write stays durable (one flushed line per message); logcat is the
 * fallback history the external collector reads after a crash. */
class AndroidFileLog : public FileLog {
public:
    explicit AndroidFileLog(const char *fileName)
        : FileLog(fileName) {}

    void logStringV(const char *inLoggerName, int inLevel,
                    const char *inFormatString, va_list inArgList) override {
        // Durable file write first (FileLog flushes after every line).
        FileLog::logStringV(inLoggerName, inLevel, inFormatString, inArgList);

        va_list copy;
        va_copy(copy, inArgList);
        __android_log_vprint(levelToPrio(inLevel), "OneLife",
                              inFormatString, copy);
        va_end(copy);
    }
};

}  // namespace

void onelineLogInit(void) {
    snprintf(logPath, sizeof(logPath), "%s/logs/game.log",
             onelineGetDataRoot());

    // AppLog takes ownership of the logger.
    AppLog::setLog(new AndroidFileLog(logPath));
    AppLog::setLoggingLevel(Log::DETAIL_LEVEL);
}

const char *onelineLogFilePath(void) {
    if (logPath[0] == '\0') {
        onelineLogInit();
    }
    return logPath;
}

#endif /* __ANDROID__ */
