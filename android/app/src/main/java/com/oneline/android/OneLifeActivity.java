package com.oneline.android;

import android.os.Bundle;
import android.util.Log;

import org.libsdl.app.SDLActivity;

/**
 * Entry activity for the OneLife / 2HOL Android port.
 *
 * We only customize the SDL2 stock frontend:
 *  - extract bundled game data into filesDir before the SDL thread starts;
 *  - declare the native library load order (SDL2 backend, SDL1.2 compat
 *    bridge, then the game main library).
 *
 * All game logic, UI and rendering remain in the native libraries.
 */
public class OneLifeActivity extends SDLActivity {

    private static final String TAG = "OneLifeActivity";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // Must run before super.onCreate(): loadLibraries() starts the SDL
        // native thread, which expects the data tree to already be in place.
        AssetExtractor.extract(this);
        super.onCreate(savedInstanceState);
        Log.i(TAG, "OneLifeActivity onCreate complete");
    }

    @Override
    protected String[] getLibraries() {
        // Order matters: SDL2 must be loaded before the compat bridge
        // (libSDL.so) dlopens it, and the game library loads last.
        return new String[] {
            "SDL2",   // upstream SDL2 shared library
            "SDL",    // sdl12-compat bridge (libSDL.so)
            "main"    // game client (libmain.so)
        };
    }
}
