/*
 * AndroidMain.cpp — native entry point for the Android port.
 *
 * SDL2's Android frontend launches the main native library by looking up
 * SDL_main in libmain.so. This entry prepares the app-private data root,
 * installs the durable logger, then hands control to the upstream game
 * entry (mainFunction in minorGems/game/platforms/SDL/gameSDL.cpp).
 *
 * No game logic or UI lives here; this is platform glue only.
 */
#include "AndroidFiles.h"
#include "AndroidLog.h"
#include "TouchController.h"

#ifdef __ANDROID__

#include <SDL_main.h>

/* Defined in the upstream SDL platform backend (gameSDL.cpp). */
extern int mainFunction(int inNumArgs, char **inArgs);

extern "C" int SDL_main(int argc, char *argv[]) {
    // Enter the app-private data directory and make sure settings/logs
    // directories exist before any game code opens relative paths.
    if (onelinePrepareDataRoot() != 0) {
        // If the private storage is unavailable, continue from CWD; the
        // game will still report missing data through the logger.
    }

    onelineLogInit();
    onelineLogInstallCrashHandler();

    int missing = onelineVerifyDataLayout();
    if (missing > 0) {
        // Asset extraction should have run on the Java side before this
        // point. Record it loudly; the external log collector picks it up.
        // NOLINTNEXTLINE: intentional early diagnostic
        printf("OneLife: warning, %d expected data entries missing\n", missing);
    }

    int rc = mainFunction(argc, argv);

    onelineTouchShutdown();
    return rc;
}

#endif /* __ANDROID__ */
