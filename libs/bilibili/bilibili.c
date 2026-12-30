// Empty stubs for the Bilibili SDK used by the mobile build.
// They only exist so the mobile native table can be resolved; no callback is
// ever invoked and every query reports failure.

#define HL_NAME(n) bilibili_##n
#include <hl.h>

typedef vclosure *bilibili_callback;

HL_PRIM bool HL_NAME(init)(bilibili_callback callback)
{
    (void)callback;
    return false;
}

HL_PRIM void HL_NAME(shutdown)()
{
}

HL_PRIM bool HL_NAME(is_sdk_init)()
{
    return false;
}

HL_PRIM void HL_NAME(login)()
{
}

HL_PRIM void HL_NAME(delete_account)(bilibili_callback callback)
{
    (void)callback;
}

HL_PRIM bool HL_NAME(is_game_owner)()
{
    return false;
}

HL_PRIM void HL_NAME(purchase_game)(bool flag, bilibili_callback callback)
{
    (void)flag;
    (void)callback;
}

HL_PRIM void HL_NAME(create_role)()
{
}

HL_PRIM void HL_NAME(show_privacy_policy)(bilibili_callback callback)
{
    (void)callback;
}

HL_PRIM void HL_NAME(show_user_agreement)(bilibili_callback callback)
{
    (void)callback;
}

HL_PRIM void HL_NAME(add_product)(vbyte *product)
{
    (void)product;
}

HL_PRIM void HL_NAME(restore_purchases)(bilibili_callback callback)
{
    (void)callback;
}

HL_PRIM void HL_NAME(purchase_dlc)(vbyte *product, bilibili_callback callback)
{
    (void)product;
    (void)callback;
}

HL_PRIM bool HL_NAME(is_dlc_owner)(vbyte *product)
{
    (void)product;
    return false;
}

HL_PRIM void HL_NAME(open_cloud_manager)(vbyte *product, bilibili_callback callback)
{
    (void)product;
    (void)callback;
}

DEFINE_PRIM(_BOOL, init, _FUN(_VOID, _I32 _BOOL _BYTES _I32));
DEFINE_PRIM(_VOID, shutdown, _NO_ARG);
DEFINE_PRIM(_BOOL, is_sdk_init, _NO_ARG);
DEFINE_PRIM(_VOID, login, _NO_ARG);
DEFINE_PRIM(_VOID, delete_account, _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_BOOL, is_game_owner, _NO_ARG);
DEFINE_PRIM(_VOID, purchase_game, _BOOL _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_VOID, create_role, _NO_ARG);
DEFINE_PRIM(_VOID, show_privacy_policy, _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_VOID, show_user_agreement, _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_VOID, add_product, _BYTES);
DEFINE_PRIM(_VOID, restore_purchases, _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_VOID, purchase_dlc, _BYTES _FUN(_VOID, _BOOL _BYTES _I32));
DEFINE_PRIM(_BOOL, is_dlc_owner, _BYTES);
DEFINE_PRIM(_VOID, open_cloud_manager, _BYTES _FUN(_VOID, _BOOL _BYTES _I32));
