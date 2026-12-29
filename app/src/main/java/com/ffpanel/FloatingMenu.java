package com.ffpanel;

import android.content.Context;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.view.*;
import android.widget.*;

public class FloatingMenu {
    private final Context ctx;
    private final View root;
    private final WindowManager wm;
    private final WindowManager.LayoutParams lp;

    public FloatingMenu(Context c) {
        ctx = c;
        wm = (WindowManager) c.getSystemService(Context.WINDOW_SERVICE);

        LinearLayout box = new LinearLayout(c);
        box.setOrientation(LinearLayout.VERTICAL);
        box.setBackgroundColor(Color.argb(220, 20, 20, 20));
        box.setPadding(24, 24, 24, 24);

        TextView title = new TextView(c);
        title.setText("FFPanel");
        title.setTextColor(Color.GREEN);
        title.setTextSize(18);
        box.addView(title);

        addToggle(box, "ESP Players", SettingsStore.espPlayers, v -> {
            SettingsStore.espPlayers = v;
            NativeBridge.setFeature("esp_players", v);
        });
        addToggle(box, "ESP Items", SettingsStore.espItems, v -> {
            SettingsStore.espItems = v;
            NativeBridge.setFeature("esp_items", v);
        });
        addToggle(box, "Aim Assist", SettingsStore.aimEnabled, v -> {
            SettingsStore.aimEnabled = v;
            NativeBridge.setFeature("aim", v);
        });
        addToggle(box, "Magic Bullet", SettingsStore.magicBullet, v -> {
            SettingsStore.magicBullet = v;
            NativeBridge.setFeature("magic", v);
        });

        Button save = new Button(c);
        save.setText("Save");
        save.setOnClickListener(v -> SettingsStore.save(c));
        box.addView(save);

        root = box;
        lp = new WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT);
        lp.gravity = Gravity.TOP | Gravity.START;
        lp.x = 40; lp.y = 200;

        title.setOnTouchListener(new View.OnTouchListener() {
            float dx, dy;
            @Override public boolean onTouch(View v, MotionEvent e) {
                switch (e.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        dx = e.getRawX() - lp.x;
                        dy = e.getRawY() - lp.y;
                        return true;
                    case MotionEvent.ACTION_MOVE:
                        lp.x = (int)(e.getRawX() - dx);
                        lp.y = (int)(e.getRawY() - dy);
                        wm.updateViewLayout(root, lp);
                        return true;
                }
                return false;
            }
        });

        wm.addView(root, lp);
    }

    private interface BoolCb { void on(boolean v); }

    private void addToggle(LinearLayout parent, String label,
                           boolean def, final BoolCb cb) {
        Switch sw = new Switch(ctx);
        sw.setText(label);
        sw.setTextColor(Color.WHITE);
        sw.setChecked(def);
        sw.setOnCheckedChangeListener((b, v) -> cb.on(v));
        parent.addView(sw);
    }

    public void destroy() {
        try { wm.removeView(root); } catch (Exception ignored) {}
    }
}
