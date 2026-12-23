/* Objects of a room that move along a way: lifts, gates, a train, falling things. */
#include "angle.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "sce_obj.h"
#include "types.h"
#include "vec.h"
#include "vu0math.h"

struct SCE_OBJ_MOVE_TBL {
    int (cSceObj::*func[3])();
};

/* False when the way is done. */
int cSceObj::move()
{
    if (!model) {
        return false;
    }

    static const SCE_OBJ_MOVE_TBL move_tbl = { { &cSceObj::move1, &cSceObj::move2, &cSceObj::move3 } };
    SCE_OBJ_MOVE_TBL tbl = move_tbl;

    return (this->*tbl.func[type])();
}

/* Gets faster, goes on, gets slower and stops at the end of the way. */
int cSceObj::move1()
{
    Vec vib_pos;
    Vec vib_ang;

    count++;
    getVibrationValue(vib_pos, vib_ang);
    switch (step) {
    case 0: {
        Vec mid;
        Vec all;
        Vec ang_mid;
        Vec ang_all;
        Vec side;
        Vec start;
        Vec end;
        Vec ang_side;
        Vec ang_start;
        Vec ang_end;

        float all_rate = start_rate + end_rate;
        if (all_rate > 1.0f) {
            start_rate /= all_rate;
            end_rate /= all_rate;
        }
        start_time = (u32)(time * start_rate + 0.9f);
        end_time = (u32)(time * end_rate + 0.9f);
        mid_time = time - (start_time + end_time);

        float sum = start_rate + end_rate;
        float rest = 1.0f - sum;
        float area = rest + sum * 0.5f;
        float mid_rate = rest / area;
        PSVECSubtract(&dst_pos, &src_pos, &all);
        PSVECScale(&all, &mid, mid_rate);
        PSVECSubtract(&dst_ang, &src_ang, &ang_all);
        PSVECScale(&ang_all, &ang_mid, mid_rate);
        if (sum > 0.0f) {
            PSVECSubtract(&all, &mid, &side);
            PSVECScale(&side, &start, start_rate / sum);
            PSVECSubtract(&side, &start, &end);
        } else {
            start.x = 0.0f;
            start.y = 0.0f;
            start.z = 0.0f;
            end.x = 0.0f;
            end.y = 0.0f;
            end.z = 0.0f;
        }
        if (sum > 0.0f) {
            PSVECSubtract(&ang_all, &ang_mid, &ang_side);
            PSVECScale(&ang_side, &ang_start, start_rate / sum);
            PSVECSubtract(&ang_side, &ang_start, &ang_end);
        } else {
            ang_start.x = 0.0f;
            ang_start.y = 0.0f;
            ang_start.z = 0.0f;
            ang_end.x = 0.0f;
            ang_end.y = 0.0f;
            ang_end.z = 0.0f;
        }
        if (start_time) {
            PSVECScale(&start, &start_accel, 2.0f / (start_time * start_time));
            PSVECScale(&ang_start, &start_ang_accel, 2.0f / (start_time * start_time));
        } else {
            start_accel.x = 0.0f;
            start_accel.y = 0.0f;
            start_accel.z = 0.0f;
            start_ang_accel.x = 0.0f;
            start_ang_accel.y = 0.0f;
            start_ang_accel.z = 0.0f;
        }
        if (end_time) {
            PSVECScale(&end, &end_accel, -2.0f / (end_time * end_time));
            PSVECScale(&ang_end, &end_ang_accel, -2.0f / (end_time * end_time));
        } else {
            end_accel.x = 0.0f;
            end_accel.y = 0.0f;
            end_accel.z = 0.0f;
            end_ang_accel.x = 0.0f;
            end_ang_accel.y = 0.0f;
            end_ang_accel.z = 0.0f;
        }
        if (mid_time) {
            PSVECScale(&mid, &speed, 1.0f / mid_time);
            PSVECScale(&ang_mid, &ang_speed, 1.0f / mid_time);
        } else {
            PSVECScale(&start_accel, &speed, start_time);
            PSVECScale(&start_ang_accel, &ang_speed, start_time);
        }
        count = 1;
        step++;
    }
    case 1:
        if (count <= start_time) {
            Vec pos;
            Vec ang;

            PSVECScale(&start_accel, &pos, count * count * 0.5f);
            PSVECScale(&start_ang_accel, &ang, count * count * 0.5f);
            PSVECAdd(&pos, &vib_pos, &pos);
            PSVECAdd(&ang, &vib_ang, &ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            return true;
        }
        step++;
    case 2:
        step++;
    case 3:
        if (count <= start_time + mid_time) {
            Vec pos;
            Vec ang;
            Vec v;

            PSVECScale(&start_accel, &pos, start_time * start_time * 0.5f);
            PSVECScale(&start_ang_accel, &ang, start_time * start_time * 0.5f);
            PSVECScale(&speed, &v, count - start_time);
            PSVECAdd(&pos, &v, &pos);
            PSVECScale(&ang_speed, &v, count - start_time);
            PSVECAdd(&ang, &v, &ang);
            PSVECAdd(&pos, &vib_pos, &pos);
            PSVECAdd(&ang, &vib_ang, &ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            return true;
        }
        step++;
    case 4:
        step++;
    case 5:
        if (count <= start_time + mid_time + end_time) {
            Vec pos;
            Vec ang;
            Vec v;
            Vec v2;

            PSVECScale(&start_accel, &pos, start_time * start_time * 0.5f);
            PSVECScale(&start_ang_accel, &ang, start_time * start_time * 0.5f);
            float t = count - (start_time + mid_time);
            PSVECScale(&speed, &v, mid_time);
            PSVECAdd(&pos, &v, &pos);
            PSVECScale(&speed, &v2, t);
            PSVECScale(&end_accel, &v, t * t * 0.5f);
            PSVECAdd(&pos, &v2, &pos);
            PSVECAdd(&pos, &v, &pos);
            PSVECScale(&ang_speed, &v, mid_time);
            PSVECAdd(&ang, &v, &ang);
            PSVECScale(&ang_speed, &v2, t);
            PSVECScale(&end_ang_accel, &v, t * t * 0.5f);
            PSVECAdd(&ang, &v2, &ang);
            PSVECAdd(&ang, &v, &ang);
            PSVECAdd(&pos, &vib_pos, &pos);
            PSVECAdd(&ang, &vib_ang, &ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            return true;
        }
        step++;
    case 6:
        setModelPos(dst_pos);
        setModelAng(dst_ang);
        step++;
    case 7:
        return false;
    }
    return true;
}

int cSceObj::move2()
{
    return true;
}

/* Gets faster all the time; jumps back when it has reached the height of the end. */
int cSceObj::move3()
{
    Vec d;

    count++;
    switch (step) {
    case 0:
        if (reverse == true) {
            PSVECScale(&start_accel, &start_accel, -1.0f);
        }
        count = 1;
        step++;
    case 1:
        PSVECAdd(&speed, &start_accel, &speed);
        d = speed;
        if (flag & SCE_OBJ_FALL_Y) {
            if (start_accel.y > 0.0f) {
                if (model->pos.y + speed.y < dst_pos.y) {
                    addPos(speed);
                    return true;
                }
            } else {
                if (model->pos.y + speed.y > dst_pos.y) {
                    addPos(speed);
                    return true;
                }
            }
            d.y -= model->pos.y + speed.y - dst_pos.y;
            addPos(d);
            speed.y = -bound * speed.y;
            if (ABSF(speed.y) > ABSF(start_accel.y)) {
                return true;
            }
        }
        step++;
    case 2:
        if (flag & SCE_OBJ_FALL_Y) {
            PSVECSubtract(&model->pos, &src_pos, &d);
            d.y = dst_pos.y - src_pos.y;
        }
        setStartPos();
        addPos(d);
        step++;
    case 3:
        return false;
    }
    return true;
}

/* Moves a model by pos within some frames; start and end: the percentages of the time in which it gets
   faster and slower. */
void cSceObj::initMove1_pos(cModel* m, u32 frames, const tagVec& pos, float start, float end)
{
    init(m, 0);
    setMove1_pos(frames, pos, start, end);
}

void cSceObj::setMove1_pos(u32 frames, const tagVec& pos, float start, float end)
{
    setMove1_all(frames, pos, org_ang, start, end, SCE_OBJ_NO_ANG);
}

void cSceObj::initMove1_ang(cModel* m, u32 frames, const tagVec& ang, float start, float end, u32 flags)
{
    flags |= SCE_OBJ_NO_POS;
    init(m, flags);
    setMove1_ang(frames, ang, start, end, flags);
}

void cSceObj::setMove1_ang(u32 frames, const tagVec& ang, float start, float end, u32 flags)
{
    setMove1_all(frames, org_pos, ang, start, end, flags | SCE_OBJ_NO_POS);
}

void cSceObj::initMove1_all(cModel* m, u32 frames, const tagVec& pos, const tagVec& ang, float start, float end, u32 flags)
{
    init(m, flags);
    setMove1_all(frames, pos, ang, start, end, flags);
}

void cSceObj::setMove1_all(u32 frames, const tagVec& pos, const tagVec& ang, float start, float end, u32 flags)
{
    type = 0;
    step = 0;
    flag = flags;
    time = frames;
    move_pos = pos;
    move_ang = ang;
    org_start_rate = start * 0.01f;
    org_end_rate = end * 0.01f;
    start_rate = org_start_rate;
    end_rate = org_end_rate;
    setSrcDstPos();
    setStartPos();
}

/* Lets a model fall (or rise) by height; rate: how much of the speed is left each time it jumps back. */
void cSceObj::initMove3_y(cModel* m, const tagVec& spd, float accel, float height, float rate)
{
    init(m, 0);
    setMove3_y(spd, accel, height, rate);
}

void cSceObj::setMove3_y(const tagVec& spd, float accel, float height, float rate)
{
    type = 2;
    step = 0;
    flag = SCE_OBJ_FALL_Y;
    move_pos.x = 0.0f;
    move_pos.y = height;
    move_pos.z = 0.0f;
    start_accel.x = 0.0f;
    start_accel.y = accel;
    start_accel.z = 0.0f;
    speed = spd;
    bound = rate;
    setSrcDstPos();
    setStartPos();
}

/* It shakes along the way and around the axis on which it turns. */
void cSceObj::getVibrationValue(tagVec& pos, tagVec& ang)
{
    if (flag & SCE_OBJ_VIBRATION) {
        pos = move_pos;
        ang = move_ang;
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            VECNormalize(&pos, &pos);
        }
        if (ang.x != 0.0f || ang.y != 0.0f || ang.z != 0.0f) {
            VECNormalize(&ang, &ang);
        }
        PSVECScale(&pos, &pos, 10.0f);
        PSVECScale(&ang, &ang, 0.017453292f);
        if (count <= vib_start_time) {
            PSVECScale(&pos, &pos, fRand1_1() * vib_start);
            PSVECScale(&ang, &ang, fRand1_1() * vib_start);
        } else if (count > time - vib_end_time) {
            PSVECScale(&pos, &pos, fRand1_1() * vib_end);
            PSVECScale(&ang, &ang, fRand1_1() * vib_end);
        } else {
            PSVECScale(&pos, &pos, fRand1_1() * vib_mid);
            PSVECScale(&ang, &ang, fRand1_1() * vib_mid);
        }
    } else {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
    }
}

void cSceObj::setSrcDstPos()
{
    if (reverse == true) {
        PSVECAdd(&org_pos, &move_pos, &src_pos);
        PSVECAdd(&org_ang, &move_ang, &src_ang);
        dst_pos = org_pos;
        dst_ang = org_ang;
    } else {
        src_pos = org_pos;
        src_ang = org_ang;
        PSVECAdd(&org_pos, &move_pos, &dst_pos);
        PSVECAdd(&org_ang, &move_ang, &dst_ang);
    }
}

void cSceObj::setStartPos()
{
    setModelPos(src_pos);
    setModelAng(src_ang);
}

void cSceObj::setEndPos()
{
    setModelPos(dst_pos);
    setModelAng(dst_ang);
}

/* Once more from the start. */
void cSceObj::setStart()
{
    setStartPos();
    step = 0;
}

void cSceObj::setReverse(bool on)
{
    if (on == true) {
        reverse = true;
    } else {
        reverse = false;
    }
    step = 0;
    if (on == true) {
        start_rate = org_end_rate;
        end_rate = org_start_rate;
    } else {
        start_rate = org_start_rate;
        end_rate = org_end_rate;
    }
    setSrcDstPos();
    setStartPos();
}

/* start_frames and end_frames: how long it shakes as at the start and as at the end. */
void cSceObj::setVibration(u16 start_frames, u16 end_frames, float start, float mid, float end)
{
    flag |= SCE_OBJ_VIBRATION;
    vib_start_time = start_frames;
    vib_end_time = end_frames;
    vib_start = start;
    vib_mid = mid;
    vib_end = end;
}
