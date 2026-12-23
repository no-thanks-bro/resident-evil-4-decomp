/* Turns a filter on as long as it lives: rain, or one that does nothing any more. */
#include "espgen44.h"
#include "esp_sub.h"
#include "espgen.h"
#include "light.h"
#include "filter05.h"
#include "filter06.h"
#include "libc.h"
#include "new.h"
#include "vector.h"

void Espgen44_Move(cEspgen*)
{
}

void Espgen44_Trans(cEspgen*)
{
}

/* Turns the filter off. */
void Espgen44_Destruct(cEspgen* gen)
{
    ESPGEN44_WORK* wk = (ESPGEN44_WORK*)gen->work;

    switch (wk->type) {
    case 0:
        Filter05SetParam(0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0);
        break;
    case 1:
        tagVEC zero;
        memset(&zero, 0, sizeof(zero));
        Filter06SetParam(0, 0, 0, 0, 0, 0.0f, 0.0f, zero, zero, 0.0f, 0);
        break;
    }
}

/* Turns a filter on: particles (5) or rain (6). */
int Espgen44_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*)
{
    ESPGEN44_WORK* wk = (ESPGEN44_WORK*)gen->work;

    if (tbl->id == 0) {
        wk->type = 0;
    } else {
        wk->type = 1;
    }
    switch (wk->type) {
    case 0:
        Filter05SetParam(tbl->prm[0] * 100 + 100, tbl->color.r, tbl->color.g, tbl->color.b, tbl->color.a, tbl->a_rate, 0.0f,
                         tbl->width * 0.005f, tbl->blend, tbl->tex_id);
        break;
    case 1:
        tagVEC speed;
        tagVEC speed_rand;
        speed.x = tbl->speed.x;
        speed.y = tbl->speed.y;
        speed.z = tbl->speed.z;
        speed_rand.x = tbl->speed_rand.x;
        speed_rand.y = tbl->speed_rand.y;
        speed_rand.z = tbl->speed_rand.z;
        Filter06SetParam(tbl->prm[0] * 100 + 100, tbl->color.r, tbl->color.g, tbl->color.b, tbl->color.a >> 1, tbl->a_rate, 0.0f,
                         speed, speed_rand, tbl->width * 0.005f, tbl->prm[1]);
        break;
    }
    return 1;
}
