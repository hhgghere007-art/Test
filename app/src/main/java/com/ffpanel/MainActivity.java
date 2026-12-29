package com.ffpanel;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.provider.Settings;

public class MainActivity extends Activity {
    @Override protected void onCreate(Bundle b) {
        super.onCreate(b);
        checkAndStart();
    }

    @Override protected void onResume() {
        super.onResume();
        checkAndStart();
    }

    private void checkAndStart() {
        if (!Settings.canDrawOverlays(this)) {
            Intent i = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                Uri.parse("package:" + getPackageName()));
            startActivity(i);
        } else {
            startForegroundService(new Intent(this, OverlayService.class));
            finish();
        }
    }
}
