#ifndef POKEHEARTGOLD_CONSTANTS_GX_H
#define POKEHEARTGOLD_CONSTANTS_GX_H

#ifndef PM_ASM
#include <nitro/gx/gxcommon.h>

#define RGB(r, g, b) (GX_RGB(r, g, b))

#define RGB_BLACK RGB(0, 0, 0)
#define RGB_WHITE RGB(31, 31, 31)
#endif

#define GX_LIGHTS_COUNT 4

#define GX_COLOR_DIMS  3
#define GX_VEC_FX_DIMS 3

#define GF_GX_CLEARCOLORDEPTH_MAX 0x7FFF

#endif // POKEHEARTGOLD_CONSTANTS_GX_H
