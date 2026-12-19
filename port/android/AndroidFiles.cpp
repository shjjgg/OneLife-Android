#include "AndroidFiles.h"

#ifdef __ANDROID__

#include <SDL_system.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

static char dataRoot[512] = {0};
static char extRoot[512]  = {0};
static char logDir[512]   = {0};

const char *onelineGetDataRoot(void) {
    if (dataRoot[0] == '\0') {
        const char *internal = SDL_AndroidGetInternalStoragePath();
        if (internal == NULL || internal[0] == '\0') {
            // Fall back to current directory if SDL storage is unavailable.
            strncpy(dataRoot, ".", sizeof(dataRoot) - 1);
        } else {
            strncpy(dataRoot, internal, sizeof(dataRoot) - 1);
        }
        mkdir(dataRoot, 0771);
    }
    return dataRoot;
}

const char *onelineGetExternalDataRoot(void) {
    if (extRoot[0] == '\0') {
        const char *external = SDL_AndroidGetExternalStoragePath();
        if (external == NULL || external[0] == '\0') {
            // Fall back to the internal root if external storage is absent.
            strncpy(extRoot, onelineGetDataRoot(), sizeof(extRoot) - 1);
        } else {
            strncpy(extRoot, external, sizeof(extRoot) - 1);
        }
        mkdir(extRoot, 0771);
        snprintf(logDir, sizeof(logDir), "%s/logs", extRoot);
        mkdir(logDir, 0771);
    }
    return extRoot;
}

int onelinePrepareDataRoot(void) {
    const char *root = onelineGetDataRoot();
    if (chdir(root) != 0) {
        return -1;
    }
    mkdir("settings", 0771);
    mkdir("logs", 0771);
    return 0;
}

const char *onelineGetLogDir(void) {
    onelineGetExternalDataRoot();
    return logDir;
}

int onelineVerifyDataLayout(void) {
    static const char *expected[] = {
        "animations", "categories", "ground", "music", "objects",
        "sounds", "sprites", "transitions", "faces", "overlays",
        "scenes", "graphics", "otherSounds", "languages", "settings",
        "reverbImpulseResponse.aiff", "wordList.txt", "dataVersionNumber.txt",
        NULL
    };

    int missing = 0;
    struct stat st;
    for (int i = 0; expected[i] != NULL; ++i) {
        if (stat(expected[i], &st) != 0) {
            ++missing;
        }
    }
    return missing;
}

#endif /* __ANDROID__ */
