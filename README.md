# OneLife / 2HOL — Android 移植工程

以**补丁 + 平台胶水**方式把 [twohoursonelife/OneLife](https://github.com/twohoursonelife/OneLife) 客户端移植到 Android。不重写游戏逻辑、不重写 UI；上游源码按 pinned 版本拉取，Android 所需的改动全部落在 `patches/` 与 `port/`。

## 技术路线

| 层 | 方案 |
| --- | --- |
| 图形后端 | 上游固定管线 OpenGL 调用由 **[gl4es](https://github.com/ptitSeb/gl4es)** 翻译成 OpenGL ES2；SDL2 创建 EGL 上下文，gl4es 作为 `libGL.so` 被 `libmain.so` 链接。即时模式/四边形/双重精度矩阵由转译层处理 |
| SDL 兼容 | 游戏仍按 **SDL 1.2** API 编写；使用官方兼容层 **[sdl12-compat](https://github.com/libsdl-org/sdl12-compat)** 桥接到 SDL2（`libSDL.so` → `libSDL2.so`），不手写翻译层 |
| 原生入口 | SDL2 Android 前端（`SDLActivity`）从 `libmain.so` 中 `dlsym("SDL_main")` 启动；入口胶水在 `port/android/AndroidMain.cpp` |
| 触屏适配 | SDL2 已把第一指合成左键鼠标；`port/touch/TouchController.cpp` 监听 SDL 事件：**第二指 = 右键**，**长按静止 400ms = 右键点击**。事件直接推入 SDL 队列，游戏点击/右键管线不变 |
| 数据布局 | 首启由 `AssetExtractor` 把 APK `assets/` 树复制到 `filesDir`，native 层 `chdir()` 到该目录后按相对路径读取 |
| 网络 | 复用上游 POSIX/Linux socket 后端；不接入 UPnP、Discord SDK、libpng/JPEG |

## 目录结构

```
OneLife-Android/
├── .github/workflows/        # GitHub Actions：拉取上游 -> 打补丁 -> 打包资产 -> 构建 APK
├── android/                 # Gradle 工程（app 模块）
│   └── app/src/main/
│       ├── java/com/oneline/android/   # OneLifeActivity / AssetExtractor
│       ├── jni/CMakeLists.txt          # SDL2 + sdl12-compat + 游戏 libmain.so
│       └── AndroidManifest.xml
├── patches/                 # 上游补丁（按编号顺序应用到对应仓库）
├── port/                    # Android 平台胶水（入口/文件/日志/触屏/GLES）
└── scripts/
    ├── upstream.conf        # 五个上游仓库的 pinned 版本
    ├── fetch-upstream.sh    # 浅克隆上游到 upstream/（不入库）
    ├── apply-patches.sh     # 按编号应用 patches/
    ├── link-assets.sh       # 把 Data7 / gameSource 数据铺到 APK assets/
    └── collect-logs.sh      # 独立于 App 进程的日志/崩溃采集 sidecar
```

## 权限

`AndroidManifest.xml` 仅声明运行所需最小权限：

- `INTERNET` / `ACCESS_NETWORK_STATE` — 连接游戏服务器
- `VIBRATE` — SDL 手柄/震动反馈
- 走 scoped storage，不申请 `WRITE_EXTERNAL_STORAGE`

## 日志与崩溃检测（独立于 App）

日志子系统是一个**独立静态库** `oneline-log`（`port/log/oneline_log.{h,cpp}`），与游戏/入口胶水解耦：游戏代码只调用 `onelog_*` 入口，不直接装配上游 `AppLog`/`FileLog`。每条消息**逐行 flush** 写到外部 App 专属目录 `Android/data/<package>/files/logs/game.log`（内部存储仅留给游戏数据），并镜像到 logcat 的 `OneLife` tag。

日志能力包括：

- 启动横幅：数据目录、内核/架构、日志路径；
- GL 信息：上下文就绪后记录 vendor/renderer/version/extensions；
- GL 错误轮询：`onelog_gl_error(tag)` 排空 `glGetError` 并归类记录；
- 崩溃信号标记：`SIGSEGV/SIGABRT/SIGBUS/SIGFPE/SIGILL/SIGSTKFLT` 触发时先写持久崩溃标记，再交还系统生成 tombstone；
- 日志按上游 `FileLog` 备份策略滚动，避免单文件无限增长。

崩溃后的检测/采集**不依赖 App 进程存活**：

- `scripts/collect-logs.sh` 通过 `adb` 在 App 外部拉取持久日志、全量/过滤 logcat、tombstone 与 ANR 列表；
- 采集脚本在进程被杀后仍可运行。

## 本地构建

前置：JDK 17、Android SDK（NDK `27.0.12077973`、CMake `3.22.1`、platforms `android-34`、build-tools `34.0.0`）。

```bash
bash scripts/fetch-upstream.sh
bash scripts/apply-patches.sh
bash scripts/link-assets.sh
cd android
./gradlew :app:assembleDebug
```

产物：`android/app/build/outputs/apk/debug/`。

## GitHub 构建

推送后由 `.github/workflows/build-apk.yml` 在 `ubuntu-latest` 上自动执行上述步骤，并把 APK 作为构建产物上传。

## 当前范围与已知事项

- ABI：首版 `arm64-v8a`；`armeabi-v7a` / x86_64 可在 `app/build.gradle` 的 `abiFilters` 中补充。
- UI 缩放/可点热区放大：复用上游 `Button` / `ClickableComponent` 命中测试；真机验收后再按 DPI 迭代。
- 大数据包（OneLifeData7）默认打入 APK；如需上架可改用 OBB / 首启下载，脚本已保留资产分离入口。
