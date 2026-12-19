/*
 * oneline_log.h — decoupled durable logging for the Android port.
 *
 * The logging subsystem lives in its own small static library (`oneline-log`),
 * separate from the game/app glue. The game code only calls the onelog_*
 * entry points; it does not set up the upstream AppLog/FileLog backend
 * directly.
 *
 * Logs are written to the app-specific external data directory
 * (<external filesDir>/logs), i.e. under Android/data/<package>/..., and are
 * mirrored to logcat. The external adb sidecar (scripts/collect-logs.sh)
 * pulls them after a crash, independently of whether the app process stays
 * alive.
 */
#ifndef ONELINE_LOG_H
#define ONELINE_LOG_H

#ifdef __ANDROID__

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Initialize the logger.
 *   @logDir  absolute directory where game.log is created (created if missing).
 * The directory should live under the app-specific external storage so logs
 * land in Android/data/<package>/....
 */
void onelog_init(const char *logDir);

/* Absolute path of the current durable log file. */
const char *onelog_path(void);

/* printf-style informational message routed to the durable log + logcat. */
void onelog_info(const char *fmt, ...);

/* Dump GL context information (vendor/renderer/version/extensions). */
void onelog_gl_info(void);

/* Drain the GL error flag; log any GL error found under the given tag. */
void onelog_gl_error(const char *tag);

/* Install the signal-based crash marker handler. Safe to call once. */
void onelog_install_crash_handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
#endif /* ONELINE_LOG_H */
