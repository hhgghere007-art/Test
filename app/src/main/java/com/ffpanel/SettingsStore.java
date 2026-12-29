package com.ffpanel;

import android.content.Context;
import android.content.SharedPreferences;

public class SettingsStore {
    public static boolean espPlayers = true;
    public static boolean espItems   = false;
    public static boolean espHealth  = true;
    public static boolean espNames   = true;
    public static boolean espDistance= true;
    public static boolean aimEnabled = false;
    public static boolean magicBullet= false;

    public static void load(Context c) {
        SharedPreferences sp = c.getSharedPreferences("ffpanel", 0);
        espPlayers = sp.getBoolean("esp_players", true);
        espItems   = sp.getBoolean("esp_items", false);
        espHealth  = sp.getBoolean("esp_health", true);
        espNames   = sp.getBoolean("esp_names", true);
        espDistance= sp.getBoolean("esp_distance", true);
        aimEnabled = sp.getBoolean("aim_enabled", false);
        magicBullet= sp.getBoolean("magic_bullet", false);
    }

    public static void save(Context c) {
        SharedPreferences.Editor e =
            c.getSharedPreferences("ffpanel", 0).edit();
        e.putBoolean("esp_players", espPlayers);
        e.putBoolean("esp_items",   espItems);
        e.putBoolean("esp_health",  espHealth);
        e.putBoolean("esp_names",   espNames);
        e.putBoolean("esp_distance",espDistance);
        e.putBoolean("aim_enabled", aimEnabled);
        e.putBoolean("magic_bullet",magicBullet);
        e.apply();
    }
}
