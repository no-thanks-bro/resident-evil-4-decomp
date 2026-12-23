/* move__7IdScopePv: best 99.53%, 211 = 211 instructions, order only. At the first setCharSpace the game has
   `lui v0,scope_space_x; addiu s1,s1,cMes; lb v0; addiu s0,s1,0x1FC`, ours has the `lb` right behind the `lui`.
   About 30 forms tried (inline with MessageControl& or *, Message&, int/s8/s16 parameters, reversed parameters, nested, local
   variables): all give the same order or worse. Everything else is right. */

void IdScope::move(void* p)
{
    f32* rate = (f32*)p;

    if (pG->field_0x7ee2 == 0xE) {
        f32 s = SINF((f32)(pG->field_0x8240[0] % sway_x_time) * PI_X_2 / (f32)sway_x_time) * sway_x_rate;
        f32 x = s + *rate;
        f32 c = COSF((f32)(pG->field_0x8240[0] % sway_y_time) * PI_X_2 / (f32)sway_y_time) * sway_y_rate;
        f32 y = c + *rate;
        ID_UNIT* unit0 = IdSys.unitPtr(1, (ID_CLASS)ID_SCOPE);
        ID_UNIT* unit1 = IdSys.unitPtr(2, (ID_CLASS)ID_SCOPE);

        unit0->field_0x1ac = NULL;
        unit1->field_0x1ac = NULL;
        unit0->field_0x150.x = unit0->field_0x150.y = 0.0f;
        unit0->field_0x150.z = sway_x_from + (sway_x_to - sway_x_from) * x;
        unit1->field_0x150.x = unit1->field_0x150.y = 0.0f;
        unit1->field_0x150.z = sway_y_from + (sway_y_to - sway_y_from) * y;
    }
    if (on) {
        cMes.setFontSize(2, scope_font_w, scope_font_h);
        cMes.setCharSpace(2, scope_space_x);
        cMes.setLineSpace(2, scope_space_y);
        ID_UNIT* unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_SCOPE);
        s16 x = unit->field_0xc0.x;
        s16 y = unit->field_0xc0.y;
        x = (x + 320.0f) * 0.8f;
        y = (240.0f - y) * 0.8f;
        y -= cMes.getMes(2)->getHeight() / 2;
        cMes.MesSet(0xAB, x, y, 0x200A1, 2, 0, 4);
    }
}
