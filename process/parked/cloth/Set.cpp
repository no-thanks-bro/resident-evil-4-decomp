/* Best 97.65% (regs), 5 places: the stack slots 0x50 (&center, kept over the loops) and 0x54 (i + 1) are swapped, and
   mult $v0, $s7, $v0 has its factors the other way round.
   Tried: a pointer to center made in front of the loops (worse, 94%), the product in seven forms, the loop variables
   declared at the top, the order of the three increments.
   Next idea: an inline function for the size or for the end (center and radius); RotMatrix + TransMatrix through SetPosAng. */

void Cloth::Set(tagVec ang, tagVec pos, u8 x, u8 y, float x_len, float y_len, float scale, TEXHeader** tex, _GXTexObj* tex_obj, _GXTlutObj* tlut_obj, int wave)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec front = { 0.0f, 0.0f, 1.0f };

    x_num = x;
    y_num = y;
    this->x_len = x_len;
    this->y_len = y_len;
    this->scale = scale;
    field_0x88 = wave;
    RotMatrix(mtx, ang);
    TransMatrix(mtx, pos);

    u32 size = y * sizeof(Vec);
    size = x * size;
    work = (Vec*)mem_alloc(size * 3, NULL, 0, true, 13, 16);
    if (work == NULL) {
        be_flag = 0;
    }
    Vec* p = work;
    Vec* n = work + x * y;
    Vec* s = work + x * 2 * y;
    this->pos = p;
    normal = n;
    speed = s;

    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++) {
            p->x = j * this->x_len;
            p->y = -i * this->y_len;
            if (wave != 0 && (u32)i < 4) {
                p->z = Vu0Sinf((j % 6) * 6.2831855f / 6.0f) * -2.0f;
            } else {
                p->z = 0.0f;
            }
            *s = zero;
            *n = front;
            p++;
            n++;
            s++;
        }
    }

    for (int i = 0; i < 120; i++) {
        calcSpeed(0.9f);
        move();
    }

    center.x = this->x_len * x_num * 0.5f * this->scale;
    center.y = 0.0f;
    center.z = 0.0f;
    PSMTXMultVec(mtx, &center, &center);
    radius = this->x_len * x_num * 0.5f * this->scale;
    this->tex = tex;
    this->tlut_obj = tlut_obj;
    this->tex_obj = tex_obj;
    be_flag = 0x31;
    field_0x80 = 0x80;
    field_0x81 = 0x80;
    field_0x82 = 0x80;
    field_0x83 = 0x80;
    field_0x8c = 0;
}
