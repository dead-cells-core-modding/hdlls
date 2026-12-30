// Empty stubs for the Android asset helpers used by the mobile build.
// They only exist so the mobile native table can be resolved; every call
// behaves as if the asset is unavailable.

#define HL_NAME(n) android_##n
#include <hl.h>

HL_PRIM int HL_NAME(fs_assets_get_length)(vbyte *path)
{
    (void)path;
    return 0;
}

HL_PRIM int HL_NAME(fs_assets_read_bytes)(vbyte *path, vbyte *buffer)
{
    (void)path;
    (void)buffer;
    return 0;
}

HL_PRIM int HL_NAME(fs_assets_read)(vbyte *path, bool flag)
{
    (void)path;
    (void)flag;
    return 0;
}

HL_PRIM bool HL_NAME(fs_assets_exists)(vbyte *path)
{
    (void)path;
    return false;
}

HL_PRIM int HL_NAME(fs_assets_fd_get_length)(int fd)
{
    (void)fd;
    return 0;
}

HL_PRIM int HL_NAME(fs_assets_fd_seek)(int fd, int offset, int whence)
{
    (void)fd;
    (void)offset;
    (void)whence;
    return 0;
}

HL_PRIM void HL_NAME(fs_assets_fd_close)(int fd)
{
    (void)fd;
}

HL_PRIM int HL_NAME(fs_assets_fd_read_byte)(int fd)
{
    (void)fd;
    return 0;
}

HL_PRIM int HL_NAME(fs_assets_fd_read_bytes)(int fd, vbyte *buffer, int offset, int length)
{
    (void)fd;
    (void)buffer;
    (void)offset;
    (void)length;
    return 0;
}

DEFINE_PRIM(_I32, fs_assets_get_length, _BYTES);
DEFINE_PRIM(_I32, fs_assets_read_bytes, _BYTES _BYTES);
DEFINE_PRIM(_I32, fs_assets_read, _BYTES _BOOL);
DEFINE_PRIM(_BOOL, fs_assets_exists, _BYTES);
DEFINE_PRIM(_I32, fs_assets_fd_get_length, _I32);
DEFINE_PRIM(_I32, fs_assets_fd_seek, _I32 _I32 _I32);
DEFINE_PRIM(_VOID, fs_assets_fd_close, _I32);
DEFINE_PRIM(_I32, fs_assets_fd_read_byte, _I32);
DEFINE_PRIM(_I32, fs_assets_fd_read_bytes, _I32 _BYTES _I32 _I32);
