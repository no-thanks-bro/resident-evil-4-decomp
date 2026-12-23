#include "esp04.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "include_asm.h"
#include "light.h"
#include "new.h"
#include "rnd.h"

#define SCREEN_W 512.0f
#define SCREEN_H 448.0f

static void init(cEsp04*);
static void scroll(cEsp04*);

static void (*Esp04_move_tbl[])(cEsp04*) = {
    init,
    scroll,
};

cEsp* Esp04_Create()
{
    return new cEsp04;
}

void cEsp04::move()
{
    if (ColorUpdate()) {
        if (life != 0 && time >= life) {
            PushEsp(this);
            return;
        }
        time++;
        Esp04_move_tbl[field_0x10](this);
    }
}

/* Keeps the place for the shaking. */
static void init(cEsp04* esp)
{
    esp->work.pos = esp->pos;
    esp->field_0x10 = 1;
}

/* Keeps the picture near the screen when it scrolls, shakes it and changes its alpha value. */
static void scroll(cEsp04* esp)
{
    ESP04_WORK* wk = &esp->work;

    if (esp->pos.x >= SCREEN_W) {
        while (esp->pos.x >= 0.0f) {
            esp->pos.x -= esp->width;
        }
    } else if (esp->pos.x < -esp->width) {
        while (esp->pos.x < SCREEN_W - esp->width) {
            esp->pos.x += esp->width;
        }
    }
    if (esp->pos.y >= SCREEN_H) {
        while (esp->pos.y >= 0.0f) {
            esp->pos.y -= esp->height;
        }
    } else if (esp->pos.y < -esp->height) {
        while (esp->pos.y < SCREEN_H - esp->width) {
            esp->pos.y += esp->height;
        }
    }
    if (wk->shake_x) {
        esp->pos.x = wk->pos.x + Rnd() % (wk->shake_x * 2) - wk->shake_x;
        if (esp->pos.x < -esp->width) {
            esp->pos.x += esp->width + SCREEN_W;
        }
        if (esp->pos.x > esp->width + SCREEN_W) {
            esp->pos.x -= esp->width + SCREEN_W;
        }
    }
    if (wk->shake_y) {
        esp->pos.y = wk->pos.y + Rnd() % (wk->shake_y * 2) - wk->shake_y;
        if (esp->pos.y < -esp->height) {
            esp->pos.y += esp->height + SCREEN_H;
        }
        if (esp->pos.y > esp->height + SCREEN_H) {
            esp->pos.y -= esp->height + SCREEN_H;
        }
    }
    if (wk->wait) {
        wk->wait--;
    } else if (wk->alpha_add > 0) {
        if ((int)esp->a + wk->alpha_add > 255) {
            esp->a = 255.0f;
        } else {
            esp->a += wk->alpha_add;
        }
    } else if (wk->alpha_add < 0) {
        if ((int)esp->a + wk->alpha_add < 0) {
            esp->a = 0.0f;
        } else {
            esp->a += wk->alpha_add;
        }
    }
    if (!esp->AnmMove()) {
        PushEsp(esp);
    }
}

INCLUDE_ASM(Esp04_Trans__FP4cEsp);

int cEsp04::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP04_WORK* wk = &work;

    wk->repeat = tbl->prm[0];
    wk->shake_x = tbl->prm[1];
    wk->shake_y = tbl->prm[2];
    wk->wait = tbl->prm[3];
    wk->alpha_add = tbl->prm_int[0];
    if (width < 0.1f) {
        width = 0.1f;
    }
    if (height < 0.1f) {
        height = 0.1f;
    }
    return 1;
}
