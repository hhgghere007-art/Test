package com.ffpanel;

import android.content.Context;
import android.graphics.*;
import android.view.Choreographer;
import android.view.View;

public class ESPOverlayView extends View {
    private final Paint boxP = new Paint();
    private final Paint txtP = new Paint();
    private final Paint hpP  = new Paint();
    private final Paint bgP  = new Paint();
    private boolean running = false;
    private final EspPlayer[] buf = new EspPlayer[64];

    private final Choreographer.FrameCallback cb = new Choreographer.FrameCallback() {
        @Override public void doFrame(long t) {
            invalidate();
            if (running) Choreographer.getInstance().postFrameCallback(this);
        }
    };

    public ESPOverlayView(Context c) {
        super(c);
        boxP.setStyle(Paint.Style.STROKE);
        boxP.setStrokeWidth(2f);
        boxP.setColor(Color.GREEN);
        boxP.setAntiAlias(true);
        txtP.setColor(Color.WHITE);
        txtP.setTextSize(26f);
        hpP.setStyle(Paint.Style.FILL);
        hpP.setColor(Color.RED);
        bgP.setColor(Color.argb(140, 0, 0, 0));
        for (int i = 0; i < buf.length; i++) buf[i] = new EspPlayer();
    }

    public void start() {
        running = true;
        Choreographer.getInstance().postFrameCallback(cb);
    }
    public void stop() { running = false; }

    @Override protected void onDraw(Canvas cv) {
        if (!NativeBridge.isReady()) return;
        int n = NativeBridge.pollPlayers(buf);
        int W = getWidth(), H = getHeight();
        for (int i = 0; i < n; i++) {
            EspPlayer p = buf[i];
            if (p.visible == 0) continue;
            float x = p.sx * W, y = p.sy * H;
            float w = p.sw * W, h = p.sh * H;
            cv.drawRect(x, y, x + w, y + h, boxP);
            if (SettingsStore.espHealth) {
                float bh = h * Math.max(0f, Math.min(1f, p.health / 100f));
                cv.drawRect(x - 8, y, x - 2, y + h, bgP);
                cv.drawRect(x - 8, y + h - bh, x - 2, y + h, hpP);
            }
            if (SettingsStore.espDistance) {
                cv.drawText(String.format("%.0fm", p.distance), x, y - 4, txtP);
            }
            if (SettingsStore.espNames && p.name != null) {
                cv.drawText(p.name, x, y - 30, txtP);
            }
        }
    }
}
