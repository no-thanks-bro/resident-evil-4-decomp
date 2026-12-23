/* r0_Pan__13CameraControl: best 98.72%, order at 2 places.
   the `lui` of the smoothing number comes before the address of CamSmth in the game. The same in r0_Track and r0_RailPan: one cause, probably how the numbers at 0x3a7e04 (0.9, 0.85, 0.92, 0.8, 0.92, 0.9 x4) are declared. Tried: single extern const f32, elements of an extern const table. */

extern const f32 smooth_tbl[9];

void CameraControl::r0_Pan()
{
    _CAMERA_DATA* data = cut->data;
    CAMERA_POINT p;

    switch (step) {
    case 0:
        p.pos = data->pos[0];
        p.roll = data->roll[0];
        p.fovy = data->fovy[0];
        p.target = aim;
        point = p;
        CamSmth.rate = smooth_tbl[0];
        CamSmth.flag |= 1;
        step++;
    case 1:
        p.pos = camera.pos;
        p.roll = camera.roll;
        p.fovy = camera.fovy;
        p.target = aim;
        point = p;
        break;
    }
}
