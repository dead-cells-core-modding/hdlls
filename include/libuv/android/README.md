# libuv 1.53.0 for Android

从 libuv 官方源码标签 v1.53.0 交叉编译。

## 内容

- `lib/<abi>/libuv.so`：共享库，SONAME 为 `libuv.so`，已剥离调试符号
- `lib/<abi>/libuv.a`：静态库，已移除调试信息
- `include/uv.h`、`include/uv/`：头文件
- `licenses/`：libuv 许可证文本

ABI：`arm64-v8a`、`armeabi-v7a`、`x86`、`x86_64`。
最低 Android API：28（Android 9.0）。

## 构建配置

- NDK r30（30.0.16248370），CMake 3.31.6，Ninja，Release
- `ANDROID_PLATFORM=android-28`
- `LIBUV_BUILD_SHARED=ON`，同时构建共享库 `uv` 和静态库 `uv_a`
- `BUILD_TESTING=OFF`、`LIBUV_BUILD_TESTS=OFF`、`LIBUV_BUILD_BENCH=OFF`
- 没有定义 `USING_UV_SHARED`；libuv 的 `uv.h` 只在 Windows 上需要该宏，Android 上不影响链接

`libuv.so` 的 `DT_NEEDED` 只有 `libdl.so`、`libm.so`、`libc.so`。

## 最低 API 说明

libuv 1.53.0 的 `src/unix/process.c` 直接调用 `posix_spawn` 系列函数，bionic 从 API 28 才声明并导出这些符号，因此这里按 API 28 构建。官方 `SUPPORTED_PLATFORMS.md` 写的 Android 7.0 / android-24 与源码实际行为不一致，按 24 或 21 配置会在编译 `process.c` 时失败。若应用 minSdk 低于 28，可以只引入 OpenAL Soft，或使用带 fork/exec 回退补丁的 libuv 源码自行重建。

## 接入

把 `lib/<abi>/libuv.so` 放进 `app/src/main/jniLibs/<abi>/`，`include/` 加入 include 路径。

CMake 中显式链接：

```cmake
target_include_directories(app PRIVATE ${LIBUV_ANDROID_DIR}/include)
target_link_directories(app PRIVATE ${LIBUV_ANDROID_DIR}/lib/${ANDROID_ABI})
target_link_libraries(app PRIVATE uv log android dl m)
```

使用静态库时把 `uv` 换成 `${LIBUV_ANDROID_DIR}/lib/${ANDROID_ABI}/libuv.a` 的完整路径。
