/* 91.85% [order], 13 places: only the order of the assignments to the members is left; two orders tried. SceAtCreateFieldAt matches with the same body. */
int SceAtCreateExecAt(cModel* model, tagVec* point, float height, u8 field_0x37, u8 hit_type, u8 who, u8 priority,
                      float ang, float width, u8 act_type, SCE_LEVEL level, void* func, void* arg, u8 task_priority)
{
    SCE_AT_DATA* at = (SCE_AT_DATA*)mem_calloc(sizeof(SCE_AT_DATA), NULL, 0, true, 13, 16);

    if (at && newId(&at->id)) {
        at->field_0x37 = field_0x37;
        at->hit_type = hit_type;
        at->who = who;
        at->act_type = act_type;
        at->level = level;
        at->priority = priority;
        at->task_priority = task_priority;
        at->parent = model;
        at->func = (void (*)(void*))func;
        at->arg = arg;
        at->flag = 7;
        at->type = 2;
        at->parts = -1;
        at->field_0x48 = (int)(ang * 0.5f * RAD_TO_DEG);
        at->field_0x49 = (int)(width * 0.5f * RAD_TO_DEG);
        AreaDataInit(&at->area, &model->pos, 1500.0f, height, AREA_TYPE_SQUARE);
        at->area.square.y = (point[0].y + point[1].y + point[2].y + point[3].y) * 0.25f;
        at->area.square.corner[0][0] = point[0].x;
        at->area.square.corner[0][1] = point[0].z;
        at->area.square.corner[1][0] = point[1].x;
        at->area.square.corner[1][1] = point[1].z;
        at->area.square.corner[2][0] = point[2].x;
        at->area.square.corner[2][1] = point[2].z;
        at->area.square.corner[3][0] = point[3].x;
        at->area.square.corner[3][1] = point[3].z;
        AddPrim(&pSceAtSys->ot[at->priority], &at->tag);
        return at->id;
    }
    return -1;
}
