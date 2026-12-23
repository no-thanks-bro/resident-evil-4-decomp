/* Shows an item in the middle of the screen, where it can be turned. */
#include "examine.h"
#include "eff_sys.h"
#include "est.h"
#include "light.h"
#include "filter.h"
#include "filter0d.h"
#include "global.h"
#include "id_sys.h"
#include "item.h"
#include "main.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2trans.h"
#include "sscrn.h"
#include "vu0math.h"

#define EXAMINE_EFF 0xD5   /* the effects of the items */
#define EXAMINE_EFF_ID 0xA001
#define EXAMINE_EFF_KIND 0x3B

static EXAMINE_DATA examine_tbl[] = {
    { 0x00, { 6e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { 0x01, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { 0x02, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { 0x03, { 0.0f, 0.0f, 4.0f }, 2.2f, 2, { 0, 0 } },
    { 0x04, { 6e+01f, 0.0f, 0.0f }, 1.0f, 4, { 0, 0 } },
    { 0x05, { 0.0f, 0.0f, 4e+01f }, 1.1f, 4, { 0, 0 } },
    { 0x06, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { 0x07, { 6e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x08, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x09, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x0A, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x0B, { 1e+01f, 0.0f, 0.0f }, 1.0f, 4, { 1, 1 } },
    { 0x0C, { -3e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x0D, { -2e+01f, 0.0f, 2e+01f }, 1.7f, 4, { 0, 0 } },
    { 0x0E, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { 0x0F, { 6e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0x10, { -15.0f, 0.0f, -15.0f }, 2.4f, 2, { 0, 0 } },
    { 0x11, { -15.0f, 0.0f, -25.0f }, 2.0f, 4, { 0, 0 } },
    { 0x12, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0x13, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0x14, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0x15, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0x16, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0x17, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { 0x18, { 6e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { 0x19, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { 0x1A, { 5e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x1B, { 3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x1C, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { 0x1D, { 5e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x1E, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x1F, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x20, { 6e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x21, { -3e+01f, 0.0f, -2e+01f }, 1.4f, 0, { 0, 0 } },
    { 0x22, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { 0x23, { -3e+01f, 0.0f, -2e+01f }, 1.5f, 0, { 0, 0 } },
    { 0x24, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { 0x25, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { 0x26, { 0.0f, 0.0f, 0.0f }, 2.3f, 2, { 0, 0 } },
    { 0x27, { -3e+01f, 0.0f, -14.0f }, 1.5f, 0, { 0, 0 } },
    { 0x28, { 0.0f, 0.0f, -8.0f }, 1.8f, 0, { 0, 0 } },
    { 0x29, { 7e+01f, 0.0f, 2e+01f }, 2.1f, 4, { 0, 0 } },
    { 0x2A, { 7e+01f, 0.0f, 2e+01f }, 1.5f, 4, { 0, 0 } },
    { 0x2B, { 7e+01f, 0.0f, 14.0f }, 1.8f, 4, { 0, 0 } },
    { 0x2C, { -3e+01f, 0.0f, 4.0f }, 2.4f, 2, { 0, 0 } },
    { 0x2D, { 0.0f, 0.0f, 5.0f }, 2.1f, 2, { 0, 0 } },
    { 0x2E, { 0.0f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { 0x2F, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { 0x30, { -3e+01f, 0.0f, 12.0f }, 1.6f, 4, { 0, 0 } },
    { 0x31, { -3e+01f, 0.0f, 12.0f }, 2.0f, 4, { 0, 0 } },
    { 0x32, { -25.0f, 0.0f, 12.0f }, 2.0f, 4, { 0, 0 } },
    { 0x33, { -3e+01f, 0.0f, 12.0f }, 1.8f, 4, { 0, 0 } },
    { 0x34, { -3e+01f, 0.0f, -1e+01f }, 2.4f, 2, { 0, 0 } },
    { 0x35, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { 0x36, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { 0x37, { -3e+01f, 0.0f, -14.0f }, 2.0f, 0, { 0, 0 } },
    { 0x38, { -2e+01f, 0.0f, 2e+01f }, 1.7f, 4, { 0, 0 } },
    { 0x39, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x3A, { 7e+01f, -3e+01f, 0.0f }, 1.25f, 4, { 0, 0 } },
    { 0x3B, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x3C, { -1e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x3D, { 0.0f, 0.0f, 0.0f }, 0.8f, 4, { 0, 0 } },
    { 0x3E, { 15.0f, 0.0f, 7.0f }, 2.3f, 4, { 0, 0 } },
    { 0x3F, { 0.0f, 0.0f, 0.0f }, 1.4f, 2, { 0, 0 } },
    { 0x40, { 0.0f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x41, { 15.0f, 0.0f, 0.0f }, 2.2f, 4, { 1, 1 } },
    { 0x42, { 0.0f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x43, { 0.0f, 0.0f, 0.0f }, 1.4f, 2, { 0, 0 } },
    { 0x44, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0x45, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0x46, { 35.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x47, { 15.0f, -5.0f, -5.0f }, 2.0f, 2, { 1, 1 } },
    { 0x51, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { 0x52, { 65.0f, 0.0f, 0.0f }, 1.8f, 2, { 0, 0 } },
    { 0x53, { -3e+01f, 0.0f, -1e+01f }, 2.4f, 2, { 0, 0 } },
    { 0x56, { 1e+01f, 0.0f, 0.0f }, 1.3f, 3, { 0, 0 } },
    { 0x57, { 8e+01f, 0.0f, 0.0f }, 0.8f, 3, { 0, 0 } },
    { 0x58, { 4e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0x59, { 35.0f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0x5A, { 3e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0x5B, { 9e+01f, 0.0f, 0.0f }, 1.7f, 4, { 0, 0 } },
    { 0x5C, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x5D, { -2e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x5E, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x5F, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x60, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x61, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x62, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x63, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x64, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x65, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x66, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x67, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x68, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x69, { 7e+01f, -3e+01f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x6A, { 5e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x6B, { 0.0f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { 0x6C, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { 0x6D, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { 0x6E, { 15.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x6F, { 15.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x70, { 0.0f, 5e+01f, -65.0f }, 2.0f, 4, { 0, 0 } },
    { 0x71, { 1.2e+02f, -4e+01f, -1.2e+02f }, 1.25f, 4, { 0, 0 } },
    { 0x72, { 0.0f, 0.0f, -2e+01f }, 1.8f, 4, { 0, 0 } },
    { 0x73, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x74, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x75, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x76, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { 0x77, { 8e+01f, 0.0f, 0.0f }, 0.9f, 4, { 0, 0 } },
    { 0x78, { 2e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { 0x79, { 3e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x7A, { 7e+01f, -3e+01f, 0.0f }, 1.45f, 4, { 0, 0 } },
    { 0x7B, { 9e+01f, -3e+01f, -6e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x80, { -1.8e+02f, 3e+01f, 1.1e+02f }, 2.3f, 4, { 0, 0 } },
    { 0x81, { 9e+01f, 3e+01f, 6e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x82, { 6e+01f, -3e+01f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0x83, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x84, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x85, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x86, { -2e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x87, { -2e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0x88, { 0.0f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0x89, { 4e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0x8A, { 35.0f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0x8B, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 0, { 0, 0 } },
    { 0x8C, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x8D, { -3e+01f, 0.0f, 1e+01f }, 1.1f, 1, { 0, 0 } },
    { 0x8E, { 9e+01f, 3e+01f, 6e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x8F, { 4e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x90, { 1e+01f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0x91, { 7e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0x92, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x93, { 15.0f, 0.0f, 0.0f }, 2.6f, 4, { 1, 1 } },
    { 0x94, { -3e+01f, 0.0f, 4.0f }, 2.4f, 2, { 0, 0 } },
    { 0x95, { 0.0f, 0.0f, 0.0f }, 1.3f, 0, { 0, 0 } },
    { 0x96, { 3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0x97, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { 0x98, { 7e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { 0x99, { 0.0f, 0.0f, -5.0f }, 2.2f, 2, { 0, 0 } },
    { 0x9A, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { 0x9B, { 7e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { 0x9C, { 8e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0x9D, { -12.0f, 0.0f, 0.0f }, 2.15f, 4, { 0, 0 } },
    { 0x9E, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { 0x9F, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { 0xA0, { 4e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { 0xA1, { 8e+01f, 0.0f, 0.0f }, 0.9f, 0, { 0, 0 } },
    { 0xA2, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xA3, { 75.0f, 0.0f, 2e+01f }, 1.4f, 4, { 0, 0 } },
    { 0xA4, { 6e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0xA5, { 6e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { 0xA6, { 6e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { 0xA7, { 9e+01f, 0.0f, -7e+01f }, 1.3f, 4, { 0, 0 } },
    { 0xA8, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { 0xA9, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xAA, { -2e+01f, 0.0f, 0.0f }, 1.0f, 4, { 0, 0 } },
    { 0xAB, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { 0xAC, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xAD, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xAE, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xAF, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB0, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB1, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB2, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB3, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB4, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB5, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB6, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB7, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { 0xB8, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xB9, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { 0xBA, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { 0xBB, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { 0xBC, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xBD, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xBE, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xBF, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xC0, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xC1, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xC2, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { 0xC3, { 0.0f, -4e+01f, -6e+01f }, 1.3f, 4, { 0, 0 } },
    { 0xC4, { -1.8e+02f, 3e+01f, 1.1e+02f }, 2.3f, 4, { 0, 0 } },
    { 0xC6, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xC7, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { 0xC8, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { 0xC9, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { 0xCA, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xCB, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xCC, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xCD, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xCE, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xCF, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xD0, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { 0xD1, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xD2, { 9e+01f, 1e+01f, 9e+01f }, 0.8f, 4, { 0, 0 } },
    { 0xD3, { 8e+01f, 0.0f, 1e+01f }, 0.8f, 4, { 0, 0 } },
    { 0xD4, { -8e+01f, 0.0f, 1.7e+02f }, 0.8f, 4, { 0, 0 } },
    { 0xD5, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xD6, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xD7, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xD8, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xD9, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xDA, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xDB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { 0xDC, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xDD, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xDE, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xDF, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE0, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE1, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE2, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE3, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE4, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE5, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE6, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE7, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE8, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xE9, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xEA, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xEB, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xEC, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xED, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xEE, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xEF, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xF0, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xF1, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xF2, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { 0xF3, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
};

/* the same for the merchant's screen, looked through first */
static EXAMINE_DATA examine_tbl_sub[] = {
    { 0x11, { 0.0f, 0.0f, -5e+01f }, 1.3f, 4, { 0, 0 } },
    { 0x59, { -5.0f, 0.0f, 0.0f }, 2.1f, 4, { 0, 0 } },
    { 0x8A, { -5.0f, 0.0f, 0.0f }, 2.1f, 4, { 0, 0 } },
};

static float examine_dist_min = 5000.0f;
static float examine_dist_max = 10000.0f;
float g_rad_x = 0.0f;
static float examine_rad_min = 0.39269909f;
static float examine_rad_max = -1.0471976f;
static u16 capture_ot = OT_TYPE_0C;
static u8 capture_no = 0;
static float examine_target_rate = -0.8f;
static Vec examine_pos = { 0.0f, 0.0f, 0.0f };
static Vec examine_target = { 0.0f, 0.0f, 0.0f };
static Vec examine_up = { 0.0f, -1.0f, 0.0f };
static float examine_time = 60.0f;
static float examine_key_speed = 200.0f;
static float examine_stick_rate = -0.015f;
static float examine_stick_speed = 200.0f;
static u16 dummy_ot = OT_TYPE_0C;
static u8 dummy_no = 0;

ItemExamine itemExam;
CAMERA itemCamera;

static void captureTrans(void*) {}

static void dummyTrans(void*) {}

static EXAMINE_DATA* getExamineData(u16 id, int sub)
{
    if (sub) {
        EXAMINE_DATA* data = examine_tbl_sub;
        int num = sizeof(examine_tbl_sub) / sizeof(examine_tbl_sub[0]);
        for (int i = 0; i < num; i++, data++) {
            if (id == data->id) {
                return data;
            }
        }
    }
    EXAMINE_DATA* data = examine_tbl;
    int num = sizeof(examine_tbl) / sizeof(examine_tbl[0]);
    for (int i = 0; i < num; i++, data++) {
        if (id == data->id) {
            return data;
        }
    }
    return NULL;
}

/* Keeps the picture behind the item, blurred. */
void ItemExamine::setup()
{
    if (Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, captureTrans, (OT_TYPE)capture_ot, capture_no);
        FILTER::use_blur = 0;
        Filter0dCapture();
    }
}

void ItemExamine::idSet()
{
    SUB_SCREEN* wk = &SubScreenWk;
    ID_UNIT* unit;
    switch (mode) {
    case 0:
        id_sys = &IdSys;
        break;
    case 1:
    case 2:
        id_sys = &IdSub;
        break;
    }
    switch (mode) {
    case 1: {
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 15), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        if (itemType(id) == ITEM_TYPE_WEAPON && id != 0x52 && id != 0x41) {
            int num = 0;
            int lamp_no = 0;
            int num_no = 0;
            for (int i = 0; i < 4; i++) {
                switch (i) {
                case 0:
                    num = (int)(getPowerRatio(id, level_no[0]) * 10.0f + 0.5f);
                    lamp_no = 0x11;
                    num_no = 0xF1;
                    break;
                case 1:
                    num = (int)(getSpeedRatio(id, level_no[1]) * 100.0f + 0.5f);
                    lamp_no = 0x21;
                    num_no = 0xE1;
                    break;
                case 2:
                    num = (int)(getReloadRatio(id, level_no[2]) * 100.0f + 0.5f);
                    lamp_no = 0x31;
                    num_no = 0xD1;
                    break;
                case 3:
                    getBulletRatio(id, level_no[3]);
                    num = (int)getBulletRatio(id, level_no[3]);
                    lamp_no = 0x41;
                    num_no = 0xC1;
                    break;
                }
                int digit[3];
                if (num == 0x8000) {
                    digit[0] = 13;
                    digit[1] = 13;
                    digit[2] = 13;
                } else {
                    for (int j = 0; j < 3; j++) {
                        digit[j] = num % 10;
                        num /= 10;
                    }
                }
                int shown = 0;
                for (int j = 2; j >= 0; j--) {
                    unit = id_sys->unitPtr(num_no + j, (ID_CLASS)0x27);
                    unit->anm_flag |= 2;
                    unit->ptn_no = digit[j];
                    if (i == 3) {
                        if (!shown && digit[j] == 0) {
                            unit->be_flag &= ~ID_BE_TRANS;
                        } else {
                            shown = 1;
                            unit->be_flag |= ID_BE_TRANS;
                        }
                    } else if (i == 0 && j == 2 && digit[2] == 0) {
                        unit->be_flag &= ~ID_BE_TRANS;
                    } else {
                        unit->be_flag |= ID_BE_TRANS;
                    }
                }
                for (int j = 0; j < 6; j++) {
                    ID_UNIT* unit = id_sys->unitPtr(lamp_no + j, (ID_CLASS)0x27);
                    if (j < WeaponId2MaxLevel(id, i)) {
                        unit->be_flag |= ID_BE_TRANS;
                    } else {
                        unit->be_flag &= ~ID_BE_TRANS;
                    }
                    ID_UNIT* over = IdSub.unitPtr(1, (ID_CLASS)0x27);
                    ID_UNIT* on = IdSub.unitPtr(2, (ID_CLASS)0x27);
                    ID_UNIT* color = IdSub.unitPtr(3, (ID_CLASS)0x27);
                    int level = level_no[i];
                    if (j < level) {
                        color = WeaponId2MaxLevel(id, i) < level ? over : on;
                    }
                    unit->r0 = color->r0;
                    unit->g0 = color->g0;
                    unit->b0 = color->b0;
                    unit->a0 = color->a0;
                }
            }
        } else {
            unit = id_sys->unitPtr(0, (ID_CLASS)0x27);
            unit->be_flag &= ~ID_BE_TRANS;
            unit->stop_flag |= 0xF;
        }
        break;
    }
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 8), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 9), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        break;
    }
    switch (mode) {
    case 0:
    case 1:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(pG->core_data, 30), 0xFF, (ID_CLASS)0x26, 0xD, 0, 0);
        break;
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 7), 0xFF, (ID_CLASS)0x26, 0xD, 0, 0);
        break;
    }
}

void ItemExamine::init(u16 item_id, cModel* item_model, int item_mode)
{
    id = item_id;
    model = item_model;
    model_flag = model->be_flag;
    model_pos = model->pos;
    model_ang = model->ang;
    model_field_0x157 = model->ot_kind;
    model->be_flag |= 0x4000;
    parts_parent = model->parts->parent;
    model->parts->parent = model;
    JOINT_DATA* joint = (JOINT_DATA*)((u32)model->model_info->model_data + model->model_info->model_data->joint_offset);
    parts_pos = model->parts->pos;
    model->parts->pos.x = joint->x;
    model->parts->pos.y = joint->y;
    model->parts->pos.z = joint->z;
    parts_ang = model->parts->ang;
    model->parts->ang.x = model->parts->ang.y = model->parts->ang.z = 0.0f;
    mode = item_mode;
    idSet();
    switch (mode) {
    case 1:
        data = getExamineData(id, 1);
        break;
    case 0:
        data = getExamineData(id, 0);
        break;
    case 2:
        data = NULL;
        break;
    }
    if (mode == 0) {
        switch (id) {
        case 0x1E:
        case 0x1F:
        case 0x39:
            model->sca.x = 1.0f;
            model->sca.y = 1.0f;
            model->sca.z = 1.0f;
            break;
        case 0x9C:
            model->light_info.flag &= ~0x10;
            break;
        }
    }
    model->ot_kind = 6;
    if (data) {
        model->ang.x = data->ang[0] * PI / 180.0f;
        model->ang.y = data->ang[1] * PI / 180.0f;
        model->ang.z = data->ang[2] * PI / 180.0f;
    } else {
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = 0.0f;
    }
    model->pos.x = 0.0f;
    model->pos.y = 0.0f;
    model->pos.z = 0.0f;
    model->matUpdate();
    model->be_flag &= ~BE_MOVE;
    cParts* parts = model->getPartsPtr(0);
    if (parts) {
        PSVECScale(&parts->world, &model->pos, -1.0f);
    }
    model->matUpdate();
    model->partsMatCalc();
    model->partsWorldCalc();
    if (mode == 2) {
        Vec offset = { 0.0f, 0.0f, 0.0f };
        offset.z = examine_dist_max;
        Vec target;
        VecLinearCombination(model->getPartsPtr(0)->world, examine_target_rate, model->getPartsPtr(1)->world,
                             1.0f - examine_target_rate, target);
        PSVECScale(&target, &target, 0.5f);
        Vec pos;
        PSVECAdd(&target, &offset, &pos);
        itemCamera.target = target;
        itemCamera.pos = pos;
        itemCamera.distance = examine_dist_max;
        g_rad_x = 0.0f;
        itemCamera.roll = 0.0f;
        itemCamera.fovy = 30.0f;
        CameraSetOrientationRoll(&itemCamera);
    } else {
        u32 lit = DataAdr(pG->core_data, 22);
        if (data) {
            switch (data->light_type) {
            case 1:
                lit = DataAdr(pG->core_data, 23);
                break;
            case 2:
                lit = DataAdr(pG->core_data, 24);
                break;
            case 3:
                lit = DataAdr(pG->core_data, 25);
                break;
            case 4:
                lit = DataAdr(pG->core_data, 26);
                break;
            case 0:
            default:
                lit = DataAdr(pG->core_data, 22);
                break;
            }
        }
        for (int i = 0; i < 3; i++) {
            light[i] = LightMgr.create(lit, 0, i, 0);
        }
        LightMgr.offKind(0x7F);
        int eff = id;
        if (mode == 1) {
            switch (eff) {
            case 0x1B:
                eff = 0x96;
                break;
            case 0x0A:
                eff = 0x1B;
                break;
            case 0x89:
            case 0x8A:
                return;
            }
        } else {
            switch (eff) {
            case 0x89:
                if (pG->room_no == 0x113) {
                    return;
                }
                break;
            case 0x1B:
                eff = 0x96;
                break;
            }
        }
        u8 eff_no = eff;
        if (EspGetEstAddr(EXAMINE_EFF, eff_no, 1)) {
            EstSet(model, 0xFFFFFFFF, NULL, NULL, EXAMINE_EFF, eff_no, EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model, NULL);
        }
    }
}

/* The levels of a weapon, for its numbers and lamps */
void ItemExamine::level(s8 power, s8 speed, s8 reload, s8 bullet)
{
    level_no[0] = power;
    level_no[1] = speed;
    level_no[2] = reload;
    level_no[3] = bullet;
}

#define Clamp(x, min, max) ((x) < (min) ? (min) : (max) < (x) ? (max) : (x))

void ItemExamine::move()
{
    Mtx mtx;
    Vec axis;
    Vec origin = { 0.0f, 0.0f, 0.0f };
    int type = 0;
    float time;

    if (id == 0x93) {
        time = examine_time * 2.0f;
    } else {
        time = examine_time;
    }
    if (data) {
        switch (mode) {
        case 1:
            switch (data->axis_type[1]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        case 0:
            switch (data->axis_type[0]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        }
        switch (type) {
        case 0:
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        case 1:
            axis.x = model->mat[1][0];
            axis.y = model->mat[1][1];
            axis.z = model->mat[1][2];
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        }
    } else {
        PSMTXIdentity(mtx);
        if (mode != 2) {
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
        }
    }
    PSMTXConcat(mtx, model->mat, model->mat);
    model->partsMatCalc();
    model->partsWorldCalc();
    if (mode == 2) {
        if (Key.on & 0xC00000) {
            float dist = itemCamera.distance;
            if (Key.on & 0x400000) {
                dist += examine_key_speed;
            }
            if (Key.on & 0x800000) {
                dist -= examine_key_speed;
            }
            CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
        } else {
            float stick = Joy[0].substick_y;
            if (stick != 0.0f) {
                float dist = itemCamera.distance;
                dist += examine_stick_speed * (stick * examine_stick_rate);
                CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
            }
        }
        if (Key.stick_x) {
            Vec up = { 0.0f, 1.0f, 0.0f };
            CameraRotAxisPosRad(&itemCamera, &up, &itemCamera.target, RAD(Key.stick_x * -0.1f));
        }
        if (Key.stick_y) {
            float rad = RAD(Key.stick_y * -0.05f);
            if (rad + g_rad_x >= -1.0f * examine_rad_max) {
                rad = -1.0f * examine_rad_max - g_rad_x;
                g_rad_x = -1.0f * examine_rad_max;
            } else if (rad + g_rad_x <= -1.0f * examine_rad_min) {
                rad = -1.0f * examine_rad_min - g_rad_x;
                g_rad_x = -1.0f * examine_rad_min;
            } else {
                g_rad_x += rad;
            }
            CameraCamposRot(&itemCamera, 'X', rad);
        }
        itemCamera.roll = 0.0f;
        itemCamera.fovy = 30.0f;
        CameraSetOrientationRoll(&itemCamera);
    } else {
        cBoundingBox* box = &model->model_info->bounding_box;
        float size = box->size.x * box->size.x;
        size += box->size.y * box->size.y;
        size = SQRTF(size + box->size.z * box->size.z);
        if (data) {
            size /= data->scale;
        }
        Vec top = id_sys->unitPtr(0xF2, (ID_CLASS)0x26)->pos;
        Vec bottom = id_sys->unitPtr(0xF3, (ID_CLASS)0x26)->pos;
        Vec center;
        PSVECAdd(&top, &bottom, &center);
        PSVECScale(&center, &center, 0.5f);
        float screen = 240.0f / Vu0Tanf(RAD(30.0f) * 0.5f);
        float rad_top = Vu0Atan2f(top.y, screen);
        float rad_bottom = Vu0Atan2f(bottom.y, screen);
        float rad = Vu0Atan2f(center.y, screen);
        float dist = size * Vu0Tanf((PI - ABSF(rad_top - rad_bottom)) * 0.5f);
        float y = dist * SINF(rad);
        float z = dist * COSF(rad);
        examine_pos.y = examine_target.y = -y;
        examine_pos.z = z;
        itemCamera.pos = examine_pos;
        itemCamera.target = examine_target;
        itemCamera.up = examine_up;
        itemCamera.fovy = 30.0f;
    }
    C_MTXPerspective(itemCamera.proj, itemCamera.fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
    C_MTXLookAt(itemCamera.view, &itemCamera.pos, &itemCamera.up, &itemCamera.target);
    LightMgr.setModel2(model);
    if (!STA_CK(STATUS_FLAG_0D)) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, dummyTrans, (OT_TYPE)dummy_ot, dummy_no);
    }
}

void ItemExamine::trans() { AppendModelOt(model); }

void ItemExamine::quit()
{
    model->ot_kind = model_field_0x157;
    EffectEspDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model, NULL);
    EffectEspgenDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model);
    EffectEfmDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model);
    id_sys->kill(0xFF, (ID_CLASS)0x26);
    id_sys->kill(0xFF, (ID_CLASS)0x27);
    for (int i = 0; i < 3; i++) {
        LightMgr.destroy(light[i]);
    }
    LightMgr.onKind(0x7F);
    FILTER::use_blur = 1;
}

/* Gives the model its old place again. */
void ItemExamine::reset()
{
    model->be_flag = model_flag;
    model->pos = model_pos;
    model->ang = model_ang;
    model->ot_kind = model_field_0x157;
    model->parts->parent = parts_parent;
    model->parts->pos = parts_pos;
    model->parts->ang = parts_ang;
    model->matUpdate();
}
