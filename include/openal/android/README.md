# OpenAL Soft 1.25.2 for Android

从 OpenAL Soft 官方源码标签 1.25.2 交叉编译。

## 内容

- `lib/<abi>/libopenal.so`：SONAME 为 `libopenal.so`，已剥离调试符号
- `include/AL/`：`al.h`、`alc.h`、`alext.h`、`efx.h`、`efx-presets.h`
- `licenses/`：OpenAL Soft、pffft、fmt、Oboe 的许可证文本

ABI：`arm64-v8a`、`armeabi-v7a`、`x86`、`x86_64`。
最低 Android API：21（Android 5.0）。

## 构建配置

- NDK r30（30.0.16248370），CMake 3.31.6，Ninja，Release
- 后端：Oboe 1.11.2（AAudio + OpenSL ES 回退）和 OpenSL ES，均由库内 `dlopen` 加载系统库
- `ALSOFT_EMBED_HRTF_DATA=ON`，默认 HRTF 数据嵌入 `.so`
- `ALSOFT_UTILS=OFF`、`ALSOFT_EXAMPLES=OFF`、`ALSOFT_TESTS=OFF`
- `ANDROID_STL=c++_static`，C++ 运行库静态链接，运行时不需要 `libc++_shared.so`
- 编译选项 `-D__STDC_NO_THREADS__=1`：Android API 低于 30 时 bionic 的 `<threads.h>` 没有声明 `tss_*`，让 OpenAL Soft 使用 pthread 实现
- 编译选项 `HAVE_WFUNCTION_EFFECTS=OFF`：NDK r30 在 32 位 ARM 上会对 NEON 混音器报 `-Werror=function-effects`
- 64 位库的 LOAD 段按 0x4000（16 KB）对齐

## 接入

把 `lib/<abi>/libopenal.so` 放进 `app/src/main/jniLibs/<abi>/`，头文件目录加入 include 路径。

CMake 中显式链接：

```cmake
target_include_directories(app PRIVATE ${OPENAL_ANDROID_DIR}/include)
target_link_directories(app PRIVATE ${OPENAL_ANDROID_DIR}/lib/${ANDROID_ABI})
target_link_libraries(app PRIVATE openal log android dl m)
```

`libopenal.so` 的 `DT_NEEDED` 只有 `libdl.so`、`libm.so`、`liblog.so`、`libc.so`。
