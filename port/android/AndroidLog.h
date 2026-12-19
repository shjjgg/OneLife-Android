/*
 * AndroidLog.h — crash-independent durable logging for the Android port.
 *
 * The in-app logger writes one flushed line per message to the app-private
 * logs directory and mirrors every message to the Android logcat buffer.
 * Collection/detection is deliberately kept outside the app process: an
 * external sidecar (scripts/collect-logs.sh) pulls the log files and
 * logcat/tombstones after a crash, so analysis does not depend on the app
 * staying alive.
 */
#ifndef ONELIFE_ANDROID_LOG_H
#define ONELIFE_ANDROID_LOG_H

#ifdef __ANDROID__

#ifdef __cplusplus
extern "C" {
#endif

/* Install the durable file + logcat logger on AppLog. */
void onelineLogInit(void);

/* Absolute path of the current durable log file (under logs/). */
const char *onelineLogFilePath(void);

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
#endif /* ONELIFE_ANDROID_LOG_H */
