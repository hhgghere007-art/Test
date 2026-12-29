package com.ffpanel;

import android.app.*;
import android.content.Intent;
import android.graphics.PixelFormat;
import android.os.IBinder;
import android.view.*;
import java.io.*;

public class OverlayService extends Service {
    private WindowManager wm;
    private ESPOverlayView esp;
    private FloatingMenu menu;

    @Override public void onCreate() {
        super.onCreate();
        SettingsStore.load(this);

        Notification.Builder nb = new Notification.Builder(this)
            .setContentTitle("FFPanel")
            .setContentText("Running")
            .setSmallIcon(android.R.drawable.ic_menu_info_details);
        startForeground(1, nb.build());

        wm = (WindowManager) getSystemService(WINDOW_SERVICE);

        NativeBridge.init();
        int pid = NativeBridge.findAndOpen("com.dts.freefireth");
        loadOffsets();
        NativeBridge.setAim(0.5f, 0.3f, 180f, 800f);
        NativeBridge.setFeature("esp_players", SettingsStore.espPlayers);
        NativeBridge.setFeature("aim", SettingsStore.aimEnabled);
        NativeBridge.setFeature("magic", SettingsStore.magicBullet);
        NativeBridge.setReady(pid > 0);

        esp = new ESPOverlayView(this);
        WindowManager.LayoutParams lp = new WindowManager.LayoutParams(
            WindowManager.LayoutParams.MATCH_PARENT,
            WindowManager.LayoutParams.MATCH_PARENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE
              | WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT);
        wm.addView(esp, lp);
        esp.start();

        menu = new FloatingMenu(this);
    }

    private void loadOffsets() {
        try {
            File f = new File(getFilesDir(), "offsets.json");
            if (!f.exists()) return;
            BufferedReader br = new BufferedReader(new FileReader(f));
            String line;
            while ((line = br.readLine()) != null) {
                int c = line.indexOf(':');
                if (c < 0) continue;
                String k = line.substring(0, c)
                    .replace("\"", "").replace("{", "").replace("}", "").trim();
                String v = line.substring(c + 1)
                    .replace("\"", "").replace(",", "").trim();
                if (k.isEmpty() || v.isEmpty() || k.startsWith("_")) continue;
                if (k.equals("game_module") || k.equals("player_list_chain")
                    || k.equals("aim_function_sig") || k.equals("aim_function_mask"))
                    NativeBridge.setOffsetStr(k, v);
                else {
                    try {
                        long val = Long.parseLong(v.replace("0x", ""), 16);
                        NativeBridge.setOffset(k, val);
                    } catch (Exception ignored) {}
                }
            }
            br.close();
        } catch (Exception ignored) {}
    }

    @Override public void onDestroy() {
        if (esp != null) { esp.stop(); try { wm.removeView(esp); } catch (Exception ignored) {} }
        if (menu != null) menu.destroy();
        NativeBridge.shutdown();
        super.onDestroy();
    }

    @Override public IBinder onBind(Intent i) { return null; }
}
