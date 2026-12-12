package com.chenxuanhuang.slaythesummit;

import android.os.Bundle;
import android.system.Os;

import org.cocos2dx.lib.Cocos2dxActivity;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.IOException;

public class AppActivity extends Cocos2dxActivity {

    private void prepareGameData() throws Exception {

        File dataDir = new File(
            getFilesDir(), "assets/data"
        );

        if (!dataDir.exists() && !dataDir.mkdirs()) {
            throw new IOException("Cannot create data directory");
        }

        String[] files = getAssets().list("data");

        if (files == null || files.length == 0) {
            throw new IOException("Missing game data");
        }

        for (String name : files) {
            if (!name.endsWith(".json")) {
                continue;
            }

            try (
                InputStream input =
                    getAssets().open("data/" + name);
                FileOutputStream output =
                    new FileOutputStream(new File(dataDir, name))
            ) {
                byte[] buffer = new byte[8192];
                int length;

                while ((length = input.read(buffer)) != -1) {
                    output.write(buffer, 0, length);
                }
            }
        }

        Os.setenv(
            "SLAY_ASSET_ROOT",
            getFilesDir().getAbsolutePath(),
            true
        );
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {

        try {
            prepareGameData();
        } catch (Exception e) {
            throw new RuntimeException(
                "Failed to prepare game data", e
            );
        }

        super.setEnableVirtualButton(false);
        super.onCreate(savedInstanceState);
    }
}