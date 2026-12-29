package com.ffpanel;

public class NativeBridge {
    static { System.loadLibrary("ffpanel"); }
    public static native int     init();
    public static native int     findAndOpen(String name);
    public static native void    setOffset(String key, long value);
    public static native void    setOffsetStr(String key, String value);
    public static native void    setAim(float sens, float smooth,
                                        float fov, float bullet);
    public static native void    setFeature(String key, boolean on);
    public static native int     pollPlayers(EspPlayer[] out);
    public static native void    applyAim(float cx, float cy);
    public static native String  status();
    public static native void    shutdown();

    private static boolean ready = false;
    public static boolean isReady() { return ready; }
    public static void setReady(boolean r) { ready = r; }
}
