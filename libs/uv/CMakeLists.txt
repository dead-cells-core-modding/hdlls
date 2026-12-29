add_library(uv.hdll SHARED
    uv.c
)

set(LIBUV_ROOT ${INCLUDES_BASE_DIR}/libuv)

if(WIN32 OR ANDROID)
    target_sources(uv.hdll
        PRIVATE
            ${LIBUV_ROOT}/src/fs-poll.c
            ${LIBUV_ROOT}/src/idna.c
            ${LIBUV_ROOT}/src/inet.c
            ${LIBUV_ROOT}/src/random.c
            ${LIBUV_ROOT}/src/strscpy.c
            ${LIBUV_ROOT}/src/strtok.c
            ${LIBUV_ROOT}/src/thread-common.c
            ${LIBUV_ROOT}/src/threadpool.c
            ${LIBUV_ROOT}/src/timer.c
            ${LIBUV_ROOT}/src/uv-common.c
            ${LIBUV_ROOT}/src/uv-data-getter-setters.c
            ${LIBUV_ROOT}/src/version.c
    )
endif()

if(WIN32)
    target_sources(uv.hdll
        PRIVATE
            ${LIBUV_ROOT}/src/win/async.c
            ${LIBUV_ROOT}/src/win/core.c
            ${LIBUV_ROOT}/src/win/detect-wakeup.c
            ${LIBUV_ROOT}/src/win/dl.c
            ${LIBUV_ROOT}/src/win/error.c
            ${LIBUV_ROOT}/src/win/fs-event.c
            ${LIBUV_ROOT}/src/win/fs.c
            ${LIBUV_ROOT}/src/win/getaddrinfo.c
            ${LIBUV_ROOT}/src/win/getnameinfo.c
            ${LIBUV_ROOT}/src/win/handle.c
            ${LIBUV_ROOT}/src/win/loop-watcher.c
            ${LIBUV_ROOT}/src/win/pipe.c
            ${LIBUV_ROOT}/src/win/poll.c
            ${LIBUV_ROOT}/src/win/process-stdio.c
            ${LIBUV_ROOT}/src/win/process.c
            ${LIBUV_ROOT}/src/win/signal.c
            ${LIBUV_ROOT}/src/win/snprintf.c
            ${LIBUV_ROOT}/src/win/stream.c
            ${LIBUV_ROOT}/src/win/tcp.c
            ${LIBUV_ROOT}/src/win/thread.c
            ${LIBUV_ROOT}/src/win/tty.c
            ${LIBUV_ROOT}/src/win/udp.c
            ${LIBUV_ROOT}/src/win/util.c
            ${LIBUV_ROOT}/src/win/winapi.c
            ${LIBUV_ROOT}/src/win/winsock.c
    )
elseif(ANDROID)
    target_sources(uv.hdll
        PRIVATE
            ${LIBUV_ROOT}/src/unix/async.c
            ${LIBUV_ROOT}/src/unix/core.c
            ${LIBUV_ROOT}/src/unix/dl.c
            ${LIBUV_ROOT}/src/unix/fs.c
            ${LIBUV_ROOT}/src/unix/getaddrinfo.c
            ${LIBUV_ROOT}/src/unix/getnameinfo.c
            ${LIBUV_ROOT}/src/unix/loop-watcher.c
            ${LIBUV_ROOT}/src/unix/loop.c
            ${LIBUV_ROOT}/src/unix/pipe.c
            ${LIBUV_ROOT}/src/unix/poll.c
            ${LIBUV_ROOT}/src/unix/process.c
            ${LIBUV_ROOT}/src/unix/random-devurandom.c
            ${LIBUV_ROOT}/src/unix/signal.c
            ${LIBUV_ROOT}/src/unix/stream.c
            ${LIBUV_ROOT}/src/unix/tcp.c
            ${LIBUV_ROOT}/src/unix/thread.c
            ${LIBUV_ROOT}/src/unix/tty.c
            ${LIBUV_ROOT}/src/unix/udp.c
            ${LIBUV_ROOT}/src/unix/linux.c
            ${LIBUV_ROOT}/src/unix/procfs-exepath.c
            ${LIBUV_ROOT}/src/unix/proctitle.c
            ${LIBUV_ROOT}/src/unix/random-getentropy.c
            ${LIBUV_ROOT}/src/unix/random-getrandom.c
            ${LIBUV_ROOT}/src/unix/random-sysctl-linux.c
    )
else()
    # libuv1-dev does not ship CMake config files; find the library and headers directly
    find_library(LibUV_LIBRARIES NAMES uv libuv)
    find_path(LibUV_INCLUDE_DIRS NAMES uv.h)
    if(NOT LibUV_LIBRARIES OR NOT LibUV_INCLUDE_DIRS)
        message(FATAL_ERROR "libuv not found — install libuv1-dev (libuv.so + uv.h)")
    endif()
    set(LibUV_FOUND TRUE)
endif()

set_as_hdll(uv)
target_link_libraries(uv.hdll
    libhl
)
if(WIN32)
    target_include_directories(uv.hdll
        PRIVATE
        ${LIBUV_ROOT}/include
        ${LIBUV_ROOT}/src
    )
    target_link_libraries(uv.hdll
        psapi
        user32
        advapi32
        iphlpapi
        userenv
        ws2_32
        dbghelp
        ole32
        shell32
        synchronization
    )
    target_compile_definitions(uv.hdll
        PRIVATE
        WIN32_LEAN_AND_MEAN
        _WIN32_WINNT=0x0A00
        _CRT_DECLARE_NONSTDC_NAMES=0
        UV_EXPORTS
        BUILDING_UV_SHARED
    )
elseif(ANDROID)
    target_include_directories(uv.hdll
        PRIVATE
        ${LIBUV_ROOT}/include
        ${LIBUV_ROOT}/src
    )
    target_link_libraries(uv.hdll
        dl
    )
    target_compile_definitions(uv.hdll
        PRIVATE
        _FILE_OFFSET_BITS=64
        _LARGEFILE_SOURCE
        _GNU_SOURCE
    )
else()
    target_include_directories(uv.hdll
        PRIVATE
        ${LibUV_INCLUDE_DIRS}
    )
    # Link libuv (--no-as-needed) and copy libuv.so alongside uv.hdll
    hdll_copy_dependency(uv uv)
endif()

install(
    TARGETS
        uv.hdll
    DESTINATION ${HDLL_DESTINATION}
)
