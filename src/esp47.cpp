/* A sprite in screen coordinates that comes back on the other side. */
#include "esp47.h"
#include "TexSys.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "light.h"
#include "new.h"

/* The area an effect in screen coordinates lies in */
#define SCR_SIZE 448.0f

cEsp* Esp47_Create()
{
    return new cEsp47;
}

void cEsp47::move()
{
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
        }
    }
}

/* Draws the sprite again on the other side where it goes over the border. */
void Esp47_Trans(cEsp* esp)
{
    cAnm* anm;
    float w = esp->width * esp->scale;
    float h = esp->height * esp->scale;
    float ofs_x, ofs_y;
    int side;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (anm->ofs_x == 0.0f) {
        ofs_x = -0.5f;
    } else {
        ofs_x = (float)-anm->ofs_x / anm->width;
    }
    if (anm->ofs_y == 0.0f) {
        ofs_y = -0.5f;
    } else {
        ofs_y = (float)anm->ofs_y / anm->height + -1.0f;
    }
    float dx = ofs_x * w;
    float dy = ofs_y * h;
    while (esp->pos.x > 480.0f) {
        esp->pos.x -= SCR_SIZE;
    }
    while (esp->pos.x < 32.0f) {
        esp->pos.x += SCR_SIZE;
    }
    while (esp->pos.y > SCR_SIZE) {
        esp->pos.y -= SCR_SIZE;
    }
    while (esp->pos.y < 0.0f) {
        esp->pos.y += SCR_SIZE;
    }
    EspCommonTrans(esp);
    side = 0;
    if (esp->pos.x + dx < 32.0f) {
        side = 1;
        esp->pos.x += SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x -= SCR_SIZE;
    }
    if (esp->pos.x - dx > 480.0f) {
        side |= 2;
        esp->pos.x -= SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x += SCR_SIZE;
    }
    if (esp->pos.y + dy < 0.0f) {
        side |= 4;
        esp->pos.y += SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.y -= SCR_SIZE;
    }
    if (esp->pos.y - dy > SCR_SIZE) {
        side |= 8;
        esp->pos.y -= SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.y += SCR_SIZE;
    }
    if (side == 5) {
        esp->pos.x += SCR_SIZE;
        esp->pos.y += SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x -= SCR_SIZE;
        esp->pos.y -= SCR_SIZE;
    }
    if (side == 9) {
        esp->pos.x += SCR_SIZE;
        esp->pos.y -= SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x -= SCR_SIZE;
        esp->pos.y += SCR_SIZE;
    }
    if (side == 6) {
        esp->pos.x -= SCR_SIZE;
        esp->pos.y += SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x += SCR_SIZE;
        esp->pos.y -= SCR_SIZE;
    }
    if (side == 10) {
        esp->pos.x -= SCR_SIZE;
        esp->pos.y -= SCR_SIZE;
        EspCommonTrans(esp);
        esp->pos.x += SCR_SIZE;
        esp->pos.y += SCR_SIZE;
    }
}

int cEsp47::SetFreeWork(cEspSeqTbl*, u32*)
{
    return 1;
}
