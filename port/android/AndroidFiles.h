/*
 * AndroidFiles.h — data root, paths and working-directory setup for the
 * Android port.
 *
 * The game resolves all data/settings paths relative to its working
 * directory. On Android the working directory is the app-private internal
 * storage directory; bundled assets are extracted there by the Java
 * AssetExtractor before the native game starts.
 */
#ifndef ONELIFE_ANDROID_FILES_H
#define ONELIFE_ANDROID_FILES_H

#ifdef __ANDROID__

#ifdef __cplusplus
extern "C" {
#endif

/* Absolute path of the app-private data root (created if missing). */
const char *onelineGetDataRoot(void);

/* App-specific external storage root (Android/data/<package>/files).
 * Logs are written here so they live under the Android/data directory. */
const char *onelineGetExternalDataRoot(void);

/* Create settings/logs dirs and chdir() to the data root. Returns 0 on
 * success, non-zero if the root could not be entered. */
int onelinePrepareDataRoot(void);

/* Directory where durable game logs are written (external data root/logs). */
const char *onelineGetLogDir(void);

/* Verify that the expected runtime top-level data folders/files are
 * present. Returns the number of missing expected entries (0 = good). */
int onelineVerifyDataLayout(void);

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
#endif /* ONELIFE_ANDROID_FILES_H */
