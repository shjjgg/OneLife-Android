# Auto-generated source lists for the Android port.
#
# The lists mirror upstream OneLife/gameSource/makeFileList
# (LAYER_SOURCE + NEEDED_MINOR_GEMS_OBJECTS). Platform-specific upstream
# sources are selected for the Android bionic / POSIX environment
# (linux system/network backends, unix time/directory backends).
#
# Do not add game logic files here: this file only describes what gets
# compiled. Android-specific glue lives in ../../../../port.

# --- OneLife client (gameSource), paths relative to upstream/OneLife ---
set(ONELIFE_CLIENT_SOURCES
    gameSource/newbieTips.cpp
    gameSource/minitech.cpp
    gameSource/game.cpp
    gameSource/Background.cpp
    gameSource/spriteBank.cpp
    gameSource/objectBank.cpp
    gameSource/transitionBank.cpp
    gameSource/animationBank.cpp
    gameSource/whiteSprites.cpp
    gameSource/message.cpp
    gameSource/serialWebRequests.cpp
    gameSource/accountHmac.cpp
    gameSource/PageComponent.cpp
    gameSource/GamePage.cpp
    gameSource/LivingLifePage.cpp
    gameSource/pathFind.cpp
    gameSource/ageControl.cpp
    gameSource/ExtendedMessagePage.cpp
    gameSource/buttonStyle.cpp
    gameSource/Button.cpp
    gameSource/TextButton.cpp
    gameSource/RebirthChoicePage.cpp
    gameSource/TextField.cpp
    gameSource/DropdownList.cpp
    gameSource/LoadingPage.cpp
    gameSource/folderCache.cpp
    gameSource/binFolderCache.cpp
    gameSource/liveObjectSet.cpp
    commonSource/fractalNoise.cpp
    commonSource/sayLimit.cpp
    gameSource/ExistingAccountPage.cpp
    gameSource/KeyEquivalentTextButton.cpp
    gameSource/KeybindManager.cpp
    gameSource/ServerActionPage.cpp
    gameSource/FinalMessagePage.cpp
    gameSource/AutoUpdatePage.cpp
    gameSource/soundBank.cpp
    gameSource/convolution.cpp
    gameSource/fft.cpp
    gameSource/ogg.cpp
    gameSource/musicPlayer2.cpp
    gameSource/groundSprites.cpp
    gameSource/SettingsPage.cpp
    gameSource/CheckboxButton.cpp
    gameSource/ValueSlider.cpp
    gameSource/SpriteButton.cpp
    gameSource/SpriteToggleButton.cpp
    gameSource/categoryBank.cpp
    gameSource/liveAnimationTriggers.cpp
    gameSource/ReviewPage.cpp
    gameSource/TextArea.cpp
    gameSource/RadioButtonSet.cpp
    gameSource/spellCheck.cpp
    gameSource/SoundUsage.cpp
    gameSource/TwinPage.cpp
    gameSource/objectMetadata.cpp
    gameSource/emotion.cpp
    gameSource/Picker.cpp
    gameSource/ClickableComponent.cpp
    gameSource/PickableStatics.cpp
    gameSource/photos.cpp
    gameSource/lifeTokens.cpp
    gameSource/PollPage.cpp
    gameSource/fitnessScore.cpp
    gameSource/GeneticHistoryPage.cpp
    gameSource/photoCache.cpp
)

# --- minorGems engine, paths relative to upstream/minorGems ---
set(MINORGEMS_SOURCES
    # POSIX / bionic platform backends
    io/linux/TypeIOLinux.cpp
    io/file/linux/PathLinux.cpp
    io/file/unix/DirectoryUnix.cpp
    system/unix/TimeUnix.cpp
    system/linux/ThreadLinux.cpp
    system/linux/MutexLockLinux.cpp
    system/linux/BinarySemaphoreLinux.cpp
    network/linux/SocketLinux.cpp
    network/linux/HostAddressLinux.cpp
    network/linux/SocketClientLinux.cpp
    network/linux/SocketServerLinux.cpp
    network/linux/SocketPollLinux.cpp
    network/SocketManager.cpp
    network/NetworkFunctionLocks.cpp
    network/LookupThread.cpp
    network/web/WebRequest.cpp
    network/web/URLUtils.cpp

    # Utilities / settings / i18n
    util/SettingsManager.cpp
    util/TranslationManager.cpp
    util/stringUtils.cpp
    util/StringBufferOutputStream.cpp
    util/ByteBufferInputStream.cpp
    util/StringTree.cpp
    util/crc32.cpp
    formats/encodingUtils.cpp
    system/StopSignalThread.cpp
    system/FinishedSignalThread.cpp

    # Logging
    util/log/Log.cpp
    util/log/AppLog.cpp
    util/log/FileLog.cpp
    util/log/PrintLog.cpp
    util/printUtils.cpp

    # Crypto
    crypto/hashes/sha1.cpp
    crypto/cryptoRandom.cpp
    crypto/keyExchange/curve25519.cpp

    # OpenGL platform layer (patched for SDL2 + GLES1 on Android)
    # ScreenGL.cpp is the GLUT/desktop implementation. The SDL backend
    # ScreenGL_SDL.cpp already implements the ScreenGL methods on Android,
    # so the desktop TU must not be compiled (duplicate symbols otherwise).
    graphics/openGL/ScreenGL_SDL.cpp
    graphics/openGL/SingleTextureGL.cpp
    game/platforms/SDL/gameSDL.cpp
    game/platforms/openGL/gameGraphicsGL.cpp
    game/platforms/openGL/SpriteGL.cpp
    game/doublePair.cpp
    game/Font.cpp
    game/drawUtils.cpp
    game/platforms/SDL/DemoCodeChecker.cpp
    game/diffBundle/client/diffBundleClient.cpp

    # Sound
    sound/formats/aiff.cpp
    sound/filters/SoundSamples.cpp
    sound/filters/ReverbSoundFilter.cpp
    sound/filters/coefficientFilters.cpp
    sound/audioNoClip.cpp
)
