/*
 * AndroidLog.h — crash-independent durable logging for the Android port.
 *
 * The in-app logger writes one flushed line per message to the app-private
 * logs directory and mirrors every message to the Android logcat buffer.
 * Collection/detection is deliberately kept outside the app process: an
 * external sidecar (scripts/collect-logs.sh) pulls the log files and
 * logcat/tombstones after a crash, so analysis does not depend on the app
 * staying alive.
 *
 * Beyond the standard AppLog levels this layer also exposes:
 *   - onelineLogGlInfo(): dump GL vendor/renderer/version/extensions after
 *     the context is current;
 *   - onelineLogGlError(): drain glGetError and report any GL error;
 *   - a signal handler that writes a durable crash marker before the
 *     process is killed.
 */
#ifndef ONELIFE_ANDROID_LOG_H
#define ONELIFE_ANDROID_LOG_H

#ifdef __ANDROID__

#ifdef __cplusplus
extern "C" {
#endif

/* Install the durable file + logcat logger and write the startup banner. */
void onelineLogInit(void);

/* Absolute path of the current durable log file (under logs/). */
const char *onelineLogFilePath(void);

/* Dump GL context information (vendor/renderer/version/extensions).
 * No-op if no GL context is current. */
void onelineLogGlInfo(void);

/* Drain the GL error flag; log any GL error found under the given tag. */
void onelineLogGlError(const char *tag);

/* Install the signal-based crash marker handler. Safe to call once. */
void onelineLogInstallCrashHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
#endif /* ONELIFE_ANDROID_LOG_H */
