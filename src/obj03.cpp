/* A model whose parts go round along a path, one behind the other, like a chain. */
#include "obj03.h"
#include "path.h"

cObj03::cObj03()
{
    field_0x3f0 = field_0x3f1 = field_0x3f2 = field_0x3f3 = 0;
    length = 0.0f;
    path_pos = 0.0f;
    speed = 0.0f;
    field_0x400 = 0;
    atari_info.off();
    light_info.init2(1, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 500.0f, 0.0f, 0.0f }, 1);
}

void cObj03::move()
{
    float t = path_pos;

    for (int i = parts_num - 1; i >= 0; i--) {
        cParts* parts = getPartsPtr(i);
        u16 no = 0;
        PathGetMatEm(path, path_model, t, &no, parts->mat);
        t += 40.0f;
        if (t > length) {
            t -= length;
        }
    }
    path_pos += speed;
    if (path_pos > length) {
        path_pos -= length;
    }
}
