package com.oneline.android;

import android.content.Context;
import android.content.res.AssetManager;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;

/**
 * Copies the bundled game data tree from APK assets into the app-private
 * files directory before the native game starts.
 *
 * Extraction is idempotent: if the pinned data version already matches, the
 * existing files are left untouched. The native side later chdir()s to this
 * directory and resolves every data/setting path relative to it.
 */
public final class AssetExtractor {

    private static final String TAG = "OneLifeAssets";
    private static final String VERSION_FILE = "dataVersionNumber.txt";

    private AssetExtractor() {}

    public static void extract(Context context) {
        File root = context.getFilesDir();
        AssetManager assets = context.getAssets();

        if (dataUpToDate(assets, root)) {
            Log.i(TAG, "Game data already extracted at " + root.getAbsolutePath());
            return;
        }

        Log.i(TAG, "Extracting game data to " + root.getAbsolutePath());
        long start = System.currentTimeMillis();
        try {
            copyTree(assets, "", root);
        } catch (IOException e) {
            Log.e(TAG, "Asset extraction failed", e);
        }
        Log.i(TAG, "Extraction finished in " +
                (System.currentTimeMillis() - start) + " ms");
    }

    private static boolean dataUpToDate(AssetManager assets, File root) {
        try {
            String bundledVersion = readAssetVersion(assets);
            File existing = new File(root, VERSION_FILE);
            if (bundledVersion == null || !existing.exists()) {
                return false;
            }
            String existingVersion = readFile(existing);
            return bundledVersion.trim().equals(existingVersion.trim());
        } catch (IOException e) {
            return false;
        }
    }

    private static String readAssetVersion(AssetManager assets) throws IOException {
        try (InputStream in = assets.open(VERSION_FILE)) {
            return readAll(in);
        }
    }

    private static String readFile(File file) throws IOException {
        try (InputStream in = new java.io.FileInputStream(file)) {
            return readAll(in);
        }
    }

    private static String readAll(InputStream in) throws IOException {
        byte[] buffer = new byte[256];
        StringBuilder sb = new StringBuilder();
        int n;
        while ((n = in.read(buffer)) != -1) {
            sb.append(new String(buffer, 0, n, StandardCharsets.UTF_8));
        }
        return sb.toString();
    }

    private static void copyTree(AssetManager assets, String path, File outDir)
            throws IOException {
        String[] children = assets.list(path);
        if (children == null) {
            return;
        }

        for (String child : children) {
            String assetPath = path.isEmpty() ? child : path + "/" + child;
            File outFile = new File(outDir, child);

            String[] sub = assets.list(assetPath);
            if (sub != null && sub.length > 0) {
                // Directory.
                if (!outFile.exists()) {
                    outFile.mkdirs();
                }
                copyTree(assets, assetPath, outFile);
            } else {
                // File. Keep an already-extracted file in place.
                if (outFile.exists()) {
                    continue;
                }
                outFile.getParentFile().mkdirs();
                try (InputStream in = assets.open(assetPath);
                     FileOutputStream out = new FileOutputStream(outFile)) {
                    byte[] buffer = new byte[64 * 1024];
                    int n;
                    while ((n = in.read(buffer)) != -1) {
                        out.write(buffer, 0, n);
                    }
                    out.flush();
                }
            }
        }
    }
}
