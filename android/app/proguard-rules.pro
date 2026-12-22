# SDL's Java side is called from native code (JNI): keep it whole.
-keep class org.libsdl.app.** { *; }
# GameActivity.showMenu / nativeMenuResult are called from C++ by name: R8 must not strip or
# rename them (the old org.gmrunner.app rule below was left behind by the rebrand).
-keep class com.moonskulleu.underdroid.GameActivity { *; }
-keep class org.gmrunner.app.GameActivity { *; }
