# SDLActivity / native bridge must keep their class and native method names.
-keep class org.libsdl.app.** { *; }
-keep class com.oneline.android.** { *; }

# Keep JNI-visible entry points.
-keepclasseswithmembernames class * {
    native <methods>;
}
