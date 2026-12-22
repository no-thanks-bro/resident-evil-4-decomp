#include "et.h"
#include "EtcModel.h"
#include "eff_sys.h"
#include "em_window.h"
#include "light.h"
#include "new.h"
#include "vec.h"

/* The effect data of model N is number EFF_ET00 + N. */
enum { EFF_ET00 = 0x58 };

/* Windows and other breakable models: one piece of data, one texture file and one effect file each. */
int EtXX_init(u32 no, ETS_DATA* data, void** out, u8 type, char* bin, char* tpl, char* eff, u32 eff_no)
{
    u32 bin_addr = GetEtcAddr(no, bin);
    u32 tpl_addr = GetEtcAddr(no, tpl);
    cEmWindow* em = SetWindow(bin_addr, tpl_addr, &data->pos, &data->ang, type, data->field_0x32, no);

    if (em == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(no, eff), eff_no, ESP_DATALOAD_FLG_0);
    em->setEff(eff_no);
    em->setNoSuspend(1);
    if (em->ChkStatus() & 1) {
        em->SetBreakModel();
    }
    *out = em;
    return 1;
}

/* A model without files (not used) */
int EtNone_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "", "", "", 0);
}

int Et00_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et0000.bin", "et0000.tpl", "et00.eff", EFF_ET00 + 0x00);
}

int Et07_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et0700.bin", "et0700.tpl", "et07.eff", EFF_ET00 + 0x07);
}

int Et1d_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et1d00.bin", "et1d00.tpl", "et1d.eff", EFF_ET00 + 0x1D);
}

int Et25_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et2500.bin", "et2500.tpl", "et25.eff", EFF_ET00 + 0x25);
}

int Et29_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et2900.bin", "et2900.tpl", "et29.eff", EFF_ET00 + 0x29);
}

int Et2c_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et2c00.bin", "et2c00.tpl", "et2c.eff", EFF_ET00 + 0x2C);
}

int Et35_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et3500.bin", "et3500.tpl", "et35.eff", EFF_ET00 + 0x35);
}

int Et36_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et3600.bin", "et3600.tpl", "et36.eff", EFF_ET00 + 0x36);
}

int Et44_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et4400.bin", "et4400.tpl", "et44.eff", EFF_ET00 + 0x44);
}

int Et48_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et4800.bin", "et4800.tpl", "et48.eff", EFF_ET00 + 0x48);
}

int Et4a_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et4a00.bin", "et4a00.tpl", "et4a.eff", EFF_ET00 + 0x4A);
}

int Et50_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5000.bin", "et5000.tpl", "et50.eff", EFF_ET00 + 0x50);
}

int Et51_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5100.bin", "et5100.tpl", "et51.eff", EFF_ET00 + 0x51);
}

int Et52_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5200.bin", "et5200.tpl", "et52.eff", EFF_ET00 + 0x52);
}

int Et53_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5300.bin", "et5300.tpl", "et53.eff", EFF_ET00 + 0x53);
}

int Et54_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5400.bin", "et5400.tpl", "et54.eff", EFF_ET00 + 0x54);
}

int Et55_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5500.bin", "et5500.tpl", "et55.eff", EFF_ET00 + 0x55);
}

int Et56_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5600.bin", "et5600.tpl", "et56.eff", EFF_ET00 + 0x56);
}

int Et57_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5700.bin", "et5700.tpl", "et57.eff", EFF_ET00 + 0x57);
}

int Et58_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5800.bin", "et5800.tpl", "et58.eff", EFF_ET00 + 0x58);
}

int Et5a_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5a00.bin", "et5a00.tpl", "et5a.eff", EFF_ET00 + 0x5A);
}

int Et5b_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5b00.bin", "et5b00.tpl", "et5b.eff", EFF_ET00 + 0x5B);
}

int Et5c_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5c00.bin", "et5c00.tpl", "et5c.eff", EFF_ET00 + 0x5C);
}

int Et5d_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5d00.bin", "et5d00.tpl", "et5d.eff", EFF_ET00 + 0x5D);
}

int Et5e_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5e00.bin", "et5e00.tpl", "et5e.eff", EFF_ET00 + 0x5E);
}

int Et5f_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et5f00.bin", "et5f00.tpl", "et5f.eff", EFF_ET00 + 0x5F);
}

int Et60_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et6000.bin", "et6000.tpl", "et60.eff", EFF_ET00 + 0x60);
}

int Et64_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et6400.bin", "et6400.tpl", "et64.eff", EFF_ET00 + 0x64);
}

int Et65_init(u32 no, ETS_DATA* data, void** out, u8 type)
{
    return EtXX_init(no, data, out, type, "et6500.bin", "et6500.tpl", "et65.eff", EFF_ET00 + 0x65);
}

