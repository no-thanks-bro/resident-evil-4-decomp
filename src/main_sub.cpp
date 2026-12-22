#include "main_sub.h"
#include "include_asm.h"

INCLUDE_ASM(Render_init__Fv);

INCLUDE_ASM(Render_before__Fv);

INCLUDE_ASM(Render_done__Fv);

INCLUDE_ASM(Render_swap__Fv);

INCLUDE_ASM(UpdateNearClipDist__Fv);

INCLUDE_ASM(Render_checkBlurPermission__Fv);

INCLUDE_ASM(systemVISetBlack__Fi);

INCLUDE_ASM(SetScissorState__Fv);

INCLUDE_ASM(SetNoScissor__Fv);

INCLUDE_ASM(ScreenGXSet__Fv);

INCLUDE_ASM(ScreenReSize__Fii);

INCLUDE_ASM(SetScreenMode__Fv);

INCLUDE_ASM(SecToTime__FUiPUiN21);

INCLUDE_ASM(InitGameTime__Fv);

INCLUDE_ASM(GetGameTime__FPUiN20);

INCLUDE_ASM(SetGameTime__Fv);

INCLUDE_ASM(StopwatchStart__Fv);

INCLUDE_ASM(StopwatchStop__FPCc);

INCLUDE_ASM(DrawTpl__FUiiiii);

INCLUDE_ASM(DrawTexture__FPP9TEXHeadersssss);

INCLUDE_ASM(DLL_Unlink__FP14OSModuleHeader);

INCLUDE_ASM(DLL_Link__FP14OSModuleHeaderPv);
