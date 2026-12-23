/* The state of the graphics hardware, and functions of the GameCube's sound library that do nothing here. */
#include "new.h"
#include "ps2global.h"

PS2GLOBAL ps2gl;

extern "C" {

PS2TEXIMAGE* PS2TEXGet(PS2TEXFILE* file, u32 no)
{
    return &file->image[no];
}

void MIXQuit()
{
}

void SEQQuit()
{
}

void SYNQuit()
{
}

}

PS2GLOBAL::PS2GLOBAL()
{
}

PS2GLOBAL::~PS2GLOBAL()
{
}
