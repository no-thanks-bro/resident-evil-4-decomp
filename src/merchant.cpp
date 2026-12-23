/* The merchant: what he sells and buys, and what tuning a weapon costs. */
#include "merchant.h"
#include "global.h"
#include "item.h"
#include "libc.h"
#include "roomdata.h"

MERCHANT_INFO merchant_info_A = {
    { 0, 0, 0, 0 }, { -10, -10, -10 }, -10, 10000, 5, 10, { 10, 10, 20, 30, 70, 30, 10, 0, 0, 0 }
};

LEVEL_PRICE level_price[] = {
    { 0x23, { 700, 1000, 1500, 1800, 2000, 5700, 0 }, { 500, 1200, 0 }, { 400, 1000, 0 }, { 400, 600, 800, 1000, 1200, 0, 0 } },
    { 0x25, { 1500, 2000, 2400, 2800, 4500, 8000, 0 }, { 1000, 1500, 0 }, { 600, 1000, 0 }, { 600, 800, 1200, 1600, 2200, 0, 0 } },
    { 0x03, { 1500, 1700, 2000, 2500, 3500, 0, 0 }, { 0, 0, 0 }, { 600, 1500, 0 }, { 700, 1000, 1200, 1600, 2000, 3500, 0 } },
    { 0x21, { 1000, 1500, 2000, 2500, 3500, 4000, 0 }, { 1000, 2000, 0 }, { 800, 1800, 0 }, { 800, 1000, 1500, 1800, 2400, 0, 0 } },
    { 0x27, { 1500, 1800, 2400, 3000, 4000, 8000, 0 }, { 1000, 2000, 0 }, { 800, 1500, 0 }, { 800, 1000, 1500, 2000, 2500, 0, 0 } },
    { 0x29, { 2500, 3000, 3500, 5000, 7000, 15000, 0 }, { 0, 0, 0 }, { 1500, 2000, 0 }, { 1500, 2000, 2500, 0, 0, 0, 0 } },
    { 0x2C, { 1500, 2000, 2500, 3000, 4000, 4000, 0 }, { 0, 0, 0 }, { 700, 1500, 0 }, { 800, 1000, 1200, 1500, 2000, 0, 0 } },
    { 0x2D, { 2500, 2800, 3200, 4000, 6000, 0, 0 }, { 0, 0, 0 }, { 800, 1500, 0 }, { 1000, 1200, 1600, 1800, 2500, 6000, 0 } },
    { 0x94, { 2000, 2400, 2800, 3200, 5000, 12000, 0 }, { 0, 0, 0 }, { 700, 2000, 0 }, { 1000, 1200, 1500, 2000, 2500, 0, 0 } },
    { 0x2E, { 1000, 1200, 2000, 2500, 3500, 8000, 0 }, { 0, 0, 0 }, { 800, 1800, 0 }, { 600, 800, 1200, 1800, 2500, 0, 0 } },
    { 0x2F, { 1500, 1800, 2400, 3000, 4000, 0, 0 }, { 8000, 0, 0 }, { 900, 1800, 0 }, { 1000, 1200, 1500, 2000, 2500, 0, 0 } },
    { 0x30, { 700, 1400, 1800, 2400, 3500, 10000, 0 }, { 0, 0, 0 }, { 500, 1500, 0 }, { 700, 1500, 2000, 2500, 3500, 0, 0 } },
    { 0x36, { 2500, 4500, 3000, 0, 0, 0, 0 }, { 0, 0, 0 }, { 1800, 0, 0 }, { 2500, 4000, 0, 0, 0, 0, 0 } },
    { 0x34, { 2500, 2500, 3000, 3000, 3500, 5000, 0 }, { 0, 0, 0 }, { 1500, 2000, 0 }, { 1500, 1800, 2000, 2500, 3000, 0, 0 } },
    { 0x2A, { 6200, 7800, 0, 0, 0, 0, 0 }, { 0, 0, 0 }, { 2000, 3000, 0 }, { 3000, 4000, 0, 0, 0, 0, 0 } },
    { 0x37, { 4000, 5000, 7000, 9000, 12000, 20000, 0 }, { 0, 0, 0 }, { 2500, 5000, 0 }, { 1500, 2000, 2500, 3500, 5000, 0, 0 } },
};

LEVEL_INFO level_null[] = {
    { 0xFFFF },
};

LEVEL_INFO level_first[] = {
    { 0x23, { 2, 2, 2, 2 }, 0 }, { 0x2C, { 2, 1, 2, 2 }, 0 }, { 0x2E, { 2, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_styer[] = {
    { 0x30, { 2, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r10e_day[] = {
    { 0x21, { 2, 2, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_1st_night[] = {
    { 0x23, { 3, 2, 2, 3 }, 0 }, { 0x2C, { 3, 1, 2, 3 }, 0 }, { 0x2E, { 3, 1, 2, 3 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r112[] = {
    { 0x25, { 2, 2, 2, 2 }, 0 }, { 0x21, { 3, 2, 2, 3 }, 0 }, { 0x30, { 3, 1, 2, 3 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r200[] = {
    { 0x23, { 4, 3, 3, 4 }, 0 }, { 0x25, { 3, 2, 2, 3 }, 0 }, { 0x27, { 2, 2, 2, 2 }, 0 },
    { 0x29, { 2, 1, 1, 2 }, 0 }, { 0x2C, { 4, 1, 3, 4 }, 0 }, { 0x2E, { 4, 1, 3, 4 }, 0 },
    { 0x2F, { 2, 1, 2, 2 }, 0 }, { 0x30, { 4, 1, 2, 3 }, 0 }, { 0x94, { 2, 1, 1, 1 }, 0 },
    { 0x36, { 1, 1, 1, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r202[] = {
    { 0x94, { 3, 1, 1, 1 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r204[] = {
    { 0x23, { 5, 3, 3, 5 }, 0 }, { 0x25, { 4, 3, 3, 4 }, 0 }, { 0x21, { 4, 3, 3, 4 }, 0 },
    { 0x2E, { 5, 1, 3, 5 }, 0 }, { 0x2F, { 3, 1, 2, 3 }, 0 }, { 0x30, { 5, 1, 3, 3 }, 0 },
    { 0x94, { 3, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r20b[] = {
    { 0x27, { 3, 2, 2, 3 }, 0 }, { 0x29, { 3, 1, 2, 2 }, 0 }, { 0x94, { 4, 1, 2, 3 }, 0 },
    { 0x36, { 2, 1, 1, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r211[] = {
    { 0x2C, { 5, 1, 3, 5 }, 0 }, { 0x2F, { 4, 1, 3, 4 }, 0 }, { 0x30, { 6, 1, 3, 4 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r214[] = {
    { 0x23, { 6, 3, 3, 6 }, 0 }, { 0x25, { 5, 3, 3, 5 }, 0 }, { 0x21, { 5, 3, 3, 5 }, 0 },
    { 0x27, { 4, 3, 3, 4 }, 0 }, { 0x29, { 4, 1, 2, 3 }, 0 }, { 0x2E, { 6, 1, 3, 6 }, 0 },
    { 0x94, { 5, 1, 2, 4 }, 0 }, { 0x36, { 2, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r229[] = {
    { 0x2D, { 2, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r220[] = {
    { 0x94, { 5, 1, 2, 5 }, 0 }, { 0x36, { 3, 1, 2, 2 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r225[] = {
    { 0x25, { 6, 3, 3, 5 }, 0 }, { 0x21, { 6, 3, 3, 6 }, 0 }, { 0x27, { 5, 3, 3, 5 }, 0 },
    { 0x29, { 5, 1, 3, 3 }, 0 }, { 0x2C, { 6, 1, 3, 6 }, 0 }, { 0x2D, { 3, 1, 2, 3 }, 0 },
    { 0x2F, { 5, 1, 3, 5 }, 0 }, { 0x30, { 6, 1, 3, 5 }, 0 }, { 0x23, { 7, 3, 3, 6 }, 0 },
    { 0x2E, { 7, 1, 3, 6 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r227[] = {
    { 0x25, { 6, 3, 3, 6 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r22a[] = {
    { 0x27, { 6, 3, 3, 6 }, 0 }, { 0x2D, { 4, 1, 3, 4 }, 0 }, { 0x94, { 6, 1, 3, 6 }, 0 },
    { 0x30, { 6, 1, 3, 6 }, 0 }, { 0x36, { 3, 1, 2, 3 }, 0 }, { 0x25, { 7, 3, 3, 6 }, 0 },
    { 0x21, { 7, 3, 3, 6 }, 0 }, { 0x27, { 7, 3, 3, 6 }, 0 }, { 0x2C, { 7, 1, 3, 6 }, 0 },
    { 0x94, { 7, 1, 3, 6 }, 0 }, { 0x30, { 7, 1, 3, 6 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r301[] = {
    { 0x29, { 5, 1, 3, 4 }, 0 }, { 0x2D, { 5, 1, 3, 5 }, 0 }, { 0x2F, { 6, 1, 3, 6 }, 0 },
    { 0x2F, { 6, 2, 3, 6 }, 0 }, { 0x36, { 4, 1, 2, 3 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r305[] = {
    { 0x2D, { 6, 1, 3, 6 }, 0 }, { 0x2A, { 2, 1, 2, 2 }, 0 }, { 0x2D, { 6, 1, 3, 7 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r31a[] = {
    { 0x29, { 6, 1, 3, 4 }, 0 }, { 0x2A, { 3, 1, 3, 3 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r31d[] = {
    { 0x29, { 7, 1, 3, 4 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_r329[] = {
    { 0xFFFF },
};

LEVEL_INFO level_ext_normal[] = {
    { 0x03, { 6, 1, 3, 7 }, 0 }, { 0xFFFF },
};

LEVEL_INFO level_ext_sw500[] = {
    { 0x37, { 7, 1, 3, 7 }, 0 }, { 0xFFFF },
};

STOCK_INFO stock_r104[] = {
    { 0x05, 1 }, { 0x23, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x30, 1 }, { 0x44, 1 }, { 0x35, 1 }, { 0x7D, 1 },
    { 0xA9, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r102[] = {
    { 0x43, 1 }, { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r10e_day[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r10d[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r10e_night[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r112[] = {
    { 0x05, 1 }, { 0x25, 1 }, { 0x42, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r11c[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r11c_after_event[] = {
    { 0x21, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r10f[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_1st_mission[] = {
    { 0x40, 1 }, { 0xFFFF },
};

STOCK_INFO stock_2st_first[] = {
    { 0x05, 1 }, { 0x54, 1 }, { 0x7E, 1 }, { 0x27, 1 }, { 0x29, 1 }, { 0x2F, 1 }, { 0x36, 1 }, { 0x94, 1 },
    { 0x45, 1 }, { 0xAA, 1 }, { 0x21, 1 }, { 0x23, 1 }, { 0x25, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x30, 1 },
    { 0x42, 1 }, { 0x43, 1 }, { 0x44, 1 }, { 0xFFFF },
};

STOCK_INFO stock_2st_general[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r20f[] = {
    { 0x7F, 1 }, { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r229[] = {
    { 0x2D, 1 }, { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_3st_general[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r301[] = {
    { 0x55, 1 }, { 0x05, 1 }, { 0x7E, 1 }, { 0x27, 1 }, { 0x29, 1 }, { 0x2F, 1 }, { 0x36, 1 }, { 0x94, 1 },
    { 0x45, 1 }, { 0xAA, 1 }, { 0x21, 1 }, { 0x23, 1 }, { 0x25, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x30, 1 },
    { 0x42, 1 }, { 0x43, 1 }, { 0x44, 1 }, { 0x2D, 1 }, { 0x2A, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r305[] = {
    { 0x05, 1 }, { 0xFE, 1 }, { 0xFFFF },
};

STOCK_INFO stock_5st_general[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r500[] = {
    { 0x53, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r501[] = {
    { 0x10B, 1 }, { 0x05, 1 }, { 0x7D, 1 }, { 0x27, 1 }, { 0x47, 1 }, { 0x30, 1 }, { 0x2F, 1 }, { 0x45, 1 },
    { 0xFFFF },
};

STOCK_INFO stock_r506[] = {
    { 0x10C, 1 }, { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r50e[] = {
    { 0x10D, 1 }, { 0x05, 1 }, { 0x7E, 1 }, { 0x10, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r512[] = {
    { 0x10E, 1 }, { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_r518[] = {
    { 0x10F, 1 }, { 0x05, 1 }, { 0x7F, 1 }, { 0xFFFF },
};

STOCK_INFO stock_ext_general[] = {
    { 0x05, 1 }, { 0xFFFF },
};

STOCK_INFO stock_ext_normal[] = {
    { 0x03, 1 }, { 0x6D, 1 }, { 0xFFFF },
};

STOCK_INFO stock_ext_sw500[] = {
    { 0x37, 1 }, { 0xFFFF },
};

STOCK_INFO stock_ext_tompson[] = {
    { 0x34, 1 }, { 0xFFFF },
};

STOCK_INFO stock_ext_laser[] = {
    { 0x41, 1 }, { 0xFFFF },
};

PRICE_INFO g_item_price_tbl[] = {
    { 0x7F, 7300, 1 }, { 0x7E, 4000, 1 }, { 0x7D, 2400, 1 }, { 0xFE, 6000, 1 }, { 0xA9, 300, 1 },
    { 0x54, 600, 1 }, { 0x55, 900, 1 }, { 0x04, 10, 1 }, { 0x18, 24, 1 }, { 0x00, 100, 1 }, { 0x07, 30, 1 },
    { 0x20, 4, 1 }, { 0x46, 100, 1 }, { 0x6A, 10, 1 }, { 0x1A, 120, 1 }, { 0x0E, 100, 1 }, { 0x02, 200, 1 },
    { 0x01, 400, 1 }, { 0x23, 700, 1 }, { 0x25, 1320, 1 }, { 0x40, 0, 1 }, { 0x21, 1900, 1 }, { 0x27, 2250, 1 },
    { 0x03, 6850, 1 }, { 0x29, 3200, 1 }, { 0x2A, 7070, 1 }, { 0x37, 0, 1 }, { 0x2C, 1856, 1 }, { 0x94, 3032, 1 },
    { 0x2D, 4012, 1 }, { 0x2E, 1050, 1 }, { 0x2F, 3200, 1 }, { 0x30, 880, 1 }, { 0x36, 480, 1 },
    { 0x34, 65535, 1 }, { 0x35, 3000, 1 }, { 0x17, 6000, 1 }, { 0x6D, 65535, 1 }, { 0x41, 0, 1 },
    { 0x22, 65535, 1 }, { 0x42, 400, 1 }, { 0x43, 400, 1 }, { 0x44, 700, 1 }, { 0x45, 1000, 1 }, { 0xAA, 800, 1 },
    { 0xC5, 2000, 1 }, { 0x08, 60, 1 }, { 0x09, 120, 1 }, { 0x0A, 600, 1 }, { 0x95, 150, 1 }, { 0x97, 460, 1 },
    { 0x06, 100, 1 }, { 0x19, 200, 1 }, { 0x1C, 600, 1 }, { 0x12, 240, 1 }, { 0x13, 400, 1 }, { 0x14, 400, 1 },
    { 0x16, 900, 1 }, { 0xA8, 1000, 1 }, { 0x15, 2000, 1 }, { 0x05, 500, 1 }, { 0x57, 200, 1 }, { 0x56, 250, 1 },
    { 0xA1, 300, 1 }, { 0x77, 1000, 1 }, { 0x58, 1000, 1 }, { 0x89, 100, 1 }, { 0x59, 1000, 1 }, { 0x8A, 100, 1 },
    { 0x5A, 1000, 1 }, { 0x5B, 1000, 1 }, { 0x5C, 1000, 1 }, { 0x5D, 1000, 1 }, { 0x5F, 300, 1 },
    { 0x60, 300, 1 }, { 0x61, 300, 1 }, { 0x5E, 300, 1 }, { 0x62, 1000, 1 }, { 0x63, 1000, 1 }, { 0x64, 1000, 1 },
    { 0x65, 1500, 1 }, { 0x66, 1500, 1 }, { 0x67, 1500, 1 }, { 0x68, 2000, 1 }, { 0xB9, 100, 1 },
    { 0xBA, 150, 1 }, { 0xBB, 300, 1 }, { 0xB8, 450, 1 }, { 0xBC, 650, 1 }, { 0xBD, 700, 1 }, { 0xBE, 850, 1 },
    { 0xBF, 1100, 1 }, { 0xC0, 1300, 1 }, { 0xC1, 1500, 1 }, { 0xC2, 3200, 1 }, { 0xC7, 300, 1 },
    { 0xC8, 300, 1 }, { 0xC9, 300, 1 }, { 0xC6, 300, 1 }, { 0xCA, 1000, 1 }, { 0xCB, 1000, 1 }, { 0xCC, 1000, 1 },
    { 0xCD, 1500, 1 }, { 0xCE, 1500, 1 }, { 0xCF, 1500, 1 }, { 0xD0, 2000, 1 }, { 0x8F, 850, 1 },
    { 0x98, 1200, 1 }, { 0x70, 2000, 1 }, { 0x93, 1300, 1 }, { 0x90, 1000, 1 }, { 0x91, 1200, 1 },
    { 0x96, 1200, 1 }, { 0x9B, 1100, 1 }, { 0x9C, 1300, 1 }, { 0x9A, 900, 1 }, { 0x9D, 2500, 1 },
    { 0x9E, 2700, 1 }, { 0x9F, 4800, 1 }, { 0xD2, 350, 1 }, { 0xD3, 350, 1 }, { 0xD4, 350, 1 }, { 0xD1, 1500, 1 },
    { 0xD5, 2000, 1 }, { 0xD6, 2000, 1 }, { 0xD7, 2000, 1 }, { 0xD8, 2500, 1 }, { 0xD9, 2500, 1 },
    { 0xDA, 2500, 1 }, { 0xDB, 3500, 1 }, { 0xFFFF },
};

PRICE_INFO g_ada_price_tbl[] = {
    { 0x10B, 1000, 1 }, { 0x10C, 1000, 1 }, { 0x10D, 1000, 1 }, { 0x10E, 1000, 1 }, { 0x10F, 1000, 1 },
    { 0x7F, 7300, 1 }, { 0x7E, 4000, 1 }, { 0x7D, 2400, 1 }, { 0x04, 10, 1 }, { 0x18, 24, 1 }, { 0x00, 100, 1 },
    { 0x07, 30, 1 }, { 0x20, 4, 1 }, { 0x46, 100, 1 }, { 0x6A, 10, 1 }, { 0x1A, 120, 1 }, { 0x0E, 100, 1 },
    { 0x02, 200, 1 }, { 0x01, 400, 1 }, { 0x23, 700, 1 }, { 0x25, 1320, 1 }, { 0x40, 0, 1 }, { 0x21, 1900, 1 },
    { 0x27, 2250, 1 }, { 0x03, 6850, 1 }, { 0x29, 3200, 1 }, { 0x2A, 7070, 1 }, { 0x37, 0, 1 }, { 0x47, 1856, 1 },
    { 0x30, 880, 1 }, { 0x2F, 3200, 1 }, { 0x45, 1000, 1 }, { 0x53, 65535, 1 }, { 0x10, 6500, 1 },
    { 0x11, 500, 1 }, { 0x08, 60, 1 }, { 0x09, 120, 1 }, { 0x0A, 600, 1 }, { 0x95, 150, 1 }, { 0x97, 460, 1 },
    { 0x06, 100, 1 }, { 0x19, 200, 1 }, { 0x1C, 600, 1 }, { 0x12, 240, 1 }, { 0x13, 400, 1 }, { 0x14, 400, 1 },
    { 0x16, 900, 1 }, { 0xA8, 1000, 1 }, { 0x15, 2000, 1 }, { 0x05, 500, 1 }, { 0x57, 200, 1 }, { 0x56, 250, 1 },
    { 0xA1, 300, 1 }, { 0x77, 1000, 1 }, { 0x58, 1000, 1 }, { 0x89, 100, 1 }, { 0x59, 1000, 1 }, { 0x8A, 100, 1 },
    { 0x5A, 1000, 1 }, { 0x5B, 1000, 1 }, { 0x5C, 1000, 1 }, { 0x5D, 1000, 1 }, { 0x5F, 300, 1 },
    { 0x60, 300, 1 }, { 0x61, 300, 1 }, { 0x5E, 300, 1 }, { 0x62, 1000, 1 }, { 0x63, 1000, 1 }, { 0x64, 1000, 1 },
    { 0x65, 1500, 1 }, { 0x66, 1500, 1 }, { 0x67, 1500, 1 }, { 0x68, 2000, 1 }, { 0xB9, 100, 1 },
    { 0xBA, 150, 1 }, { 0xBB, 300, 1 }, { 0xB8, 450, 1 }, { 0xBC, 650, 1 }, { 0xBD, 700, 1 }, { 0xBE, 850, 1 },
    { 0xBF, 1100, 1 }, { 0xC0, 1300, 1 }, { 0xC1, 1500, 1 }, { 0xC2, 3200, 1 }, { 0xC7, 300, 1 },
    { 0xC8, 300, 1 }, { 0xC9, 300, 1 }, { 0xC6, 300, 1 }, { 0xCA, 1000, 1 }, { 0xCB, 1000, 1 }, { 0xCC, 1000, 1 },
    { 0xCD, 1500, 1 }, { 0xCE, 1500, 1 }, { 0xCF, 1500, 1 }, { 0xD0, 2000, 1 }, { 0x8F, 850, 1 },
    { 0x98, 1200, 1 }, { 0x70, 2000, 1 }, { 0x93, 1300, 1 }, { 0x90, 1000, 1 }, { 0x91, 1200, 1 },
    { 0x96, 1200, 1 }, { 0x9B, 1100, 1 }, { 0x9C, 1300, 1 }, { 0x9A, 900, 1 }, { 0x9D, 2500, 1 },
    { 0x9E, 2700, 1 }, { 0x9F, 4800, 1 }, { 0xD2, 350, 1 }, { 0xD3, 350, 1 }, { 0xD4, 350, 1 }, { 0xD1, 1500, 1 },
    { 0xD5, 2000, 1 }, { 0xD6, 2000, 1 }, { 0xD7, 2000, 1 }, { 0xD8, 2500, 1 }, { 0xD9, 2500, 1 },
    { 0xDA, 2500, 1 }, { 0xDB, 3500, 1 }, { 0xFFFF },
};

int g_item_price_tbl_num = sizeof(g_item_price_tbl) / sizeof(g_item_price_tbl[0]);
int g_ada_price_tbl_num = sizeof(g_ada_price_tbl) / sizeof(g_ada_price_tbl[0]);

MerchantCharacter merchantChar;
MERCHANT_DATA merchantData[MERCHANT_NUM];

void MerchantGameInit()
{
    for (int i = 0; i < MERCHANT_NUM; i++) {
        merchantData[i].favor = 50;
        merchantData[i].field_0x301 = 0;
        merchantData[i].discount = 0;
        merchantData[i].field_0x303 = 0;
    }
    stockDataInit(merchantData);
    levelDataInit(merchantData);
    merchantChar.setChar(NULL, NULL, NULL, NULL, NULL);
}

/* The same as MerchantRoomInit for Ada. */
static void adaRoomInit()
{
    merchantChar.setChar(&merchant_info_A, merchantData, g_ada_price_tbl, g_ada_price_tbl, level_price);
    switch (pG->room_no) {
    case 0x500:
        break;
    case 0x501:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_r501, 0);
        }
        break;
    case 0x506:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_r506, 0);
        }
        break;
    case 0x50E:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_r50e, 0);
        }
        break;
    case 0x512:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_r512, 0);
        }
        break;
    case 0x518:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_r518, 0);
        }
        break;
    case 0x508:
    case 0x50D:
    case 0x513:
    case 0x51B:
    case 0x51C:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            stockDataAdd(merchantData, stock_5st_general, 0);
        }
        break;
    }
    if (pG->clear_cnt && Flg_ck(pSys->extra_flag, 14)) {
        stockDataAdd(merchantData, stock_r500, 1);
    }
}

/* What the merchant has new in this room. */
void MerchantRoomInit()
{
    if (SYS_CK(SYSTEM_FLAG_13)) {
        adaRoomInit();
        return;
    }
    merchantChar.setChar(&merchant_info_A, merchantData, g_item_price_tbl, g_item_price_tbl, level_price);
    switch (pG->room_no) {
    case 0x104:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_first, 0);
            stockDataAdd(merchantData, stock_r104, 0);
        }
        break;
    case 0x102:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_styer, 0);
            stockDataAdd(merchantData, stock_r102, 0);
        }
        break;
    case 0x10D:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_r10d, 0);
        }
        break;
    case 0x10F:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_r10f, 0);
        }
        break;
    case 0x112:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r112, 0);
            stockDataAdd(merchantData, stock_r112, 0);
        }
        break;
    case 0x11C:
        break;
    }
    if (pG->room_no == 0x10E) {
        if (SCF_CK(SCENARIO_FLAG_27)) {
            if (!SCF_CK(SCENARIO_FLAG_2B)) {
                levelDataAdd(merchantData, level_null, 0);
                stockDataAdd(merchantData, stock_r10e_night, 0);
                SCF_ON(SCENARIO_FLAG_2B);
            }
        } else {
            if (!SCF_CK(SCENARIO_FLAG_2A)) {
                levelDataAdd(merchantData, level_r10e_day, 0);
                stockDataAdd(merchantData, stock_r10e_day, 0);
                SCF_ON(SCENARIO_FLAG_2A);
            }
        }
    }
    if (SCF_CK(SCENARIO_FLAG_27)) {
        if (!SCF_CK(SCENARIO_FLAG_32)) {
            levelDataAdd(merchantData, level_r10e_day, 0);
            levelDataAdd(merchantData, level_1st_night, 0);
            SCF_ON(SCENARIO_FLAG_32);
        }
    }
    switch (pG->room_no) {
    case 0x202:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r202, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x204:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r204, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x20B:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r20b, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x20F:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_r20f, 0);
        }
        break;
    case 0x211:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r211, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x214:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r214, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x229:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r229, 0);
            stockDataAdd(merchantData, stock_r229, 0);
        }
        break;
    case 0x220:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r220, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x225:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r225, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x227:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r227, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x22A:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r22a, 0);
            stockDataAdd(merchantData, stock_2st_general, 0);
        }
        break;
    case 0x200:
        break;
    }
    switch (pG->room_no) {
    case 0x301:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r301, 0);
            stockDataAdd(merchantData, stock_r301, 0);
        }
        break;
    case 0x305:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r305, 0);
            stockDataAdd(merchantData, stock_r305, 0);
        }
        break;
    case 0x30A:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x312:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x315:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x31A:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r31a, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x31D:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r31d, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x329:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_r329, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    case 0x331:
        if (!RoomData.checkPassed(pG->room_no, 0)) {
            levelDataAdd(merchantData, level_null, 0);
            stockDataAdd(merchantData, stock_3st_general, 0);
        }
        break;
    }
    if (pG->clear_cnt) {
        levelDataAdd(merchantData, level_ext_normal, 1);
        stockDataAdd(merchantData, stock_ext_normal, 1);
        if (Flg_ck(pSys->extra_flag, 2)) {
            levelDataAdd(merchantData, level_ext_sw500, 2);
            stockDataAdd(merchantData, stock_ext_sw500, 2);
        }
        if (Flg_ck(pSys->extra_flag, 3)) {
            stockDataAdd(merchantData, stock_ext_tompson, 2);
        }
        if (Flg_ck(pSys->extra_flag, 13)) {
            stockDataAdd(merchantData, stock_ext_laser, 2);
        }
    }
}

int MerchantDataSize()
{
    return sizeof(merchantData);
}

void MerchantDataSave(MERCHANT_DATA* data)
{
    for (int i = 0; i < MERCHANT_NUM; i++) {
        *data++ = merchantData[i];
    }
}

void MerchantDataLoad(MERCHANT_DATA* data)
{
    for (int i = 0; i < MERCHANT_NUM; i++) {
        merchantData[i] = *data++;
    }
}

void stockDataInit(MERCHANT_DATA* data)
{
    STOCK_INFO* p = data->stock;

    memset(p, 0, sizeof(data->stock));
    for (int i = 0; i < STOCK_NUM; i++, p++) {
        p->id = 0xFFFF;
    }
}

/* Of a weapon, a part and two of the grenades there is never more than one. */
static void addNum(STOCK_INFO* p, s16 num)
{
    switch (itemType(p->id)) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_PARTS:
        p->num = 1;
        break;
    case ITEM_TYPE_GRENADE:
        switch (p->id) {
        case 0x6D:
            p->num = 1;
            break;
        case 0x35:
            p->num = 1;
            break;
        default:
            p->num += num;
            break;
        }
        break;
    default:
        p->num += num;
        break;
    }
    if (p->num >= 999) {
        p->num = 999;
    }
}

/* type: 0 = not when the game is played again, 1 = always, 2 = the old things stay new */
void stockDataAdd(MERCHANT_DATA* data, STOCK_INFO* info, u32 type)
{
    STOCK_INFO* p;

    if (type == 0 && pG->clear_cnt) {
        info = stock_ext_general;
    }
    if (type != 2) {
        p = data->stock;
        for (int i = 0; i < STOCK_NUM; i++, p++) {
            if (p->id == 0xFFFF) {
                break;
            }
            p->is_new = 0;
        }
    }
    while (1) {
        if (info->id == 0xFFFF) {
            break;
        }
        p = data->stock;
        bool found = false;
        for (int i = 0; i < STOCK_NUM; i++, p++) {
            if (p->id == 0xFFFF) {
                break;
            }
            if (p->id == info->id) {
                addNum(p, info->num);
                found = true;
                break;
            }
        }
        if (pG->level >= 6 && info->id == 0xFE) {
            found = true;
        }
        if (!found) {
            p = data->stock;
            for (int i = 0; i < STOCK_NUM; i++, p++) {
                if (p->id == 0xFFFF) {
                    p->id = info->id;
                    addNum(p, info->num);
                    p->is_new = 1;
                    break;
                }
            }
        }
        info++;
    }
}

void levelDataInit(MERCHANT_DATA* data)
{
    LEVEL_INFO* p = data->level;

    memset(p, 0, sizeof(data->level));
    for (int i = 0; i < LEVEL_NUM; i++, p++) {
        p->id = 0xFFFF;
    }
}

void levelDataAdd(MERCHANT_DATA* data, LEVEL_INFO* info, u32 type)
{
    LEVEL_INFO* p;

    if (type == 0 && pG->clear_cnt) {
        return;
    }
    if (type != 2) {
        p = data->level;
        for (int i = 0; i < LEVEL_NUM; i++, p++) {
            if (p->id == 0xFFFF) {
                break;
            }
            p->is_new = 0;
        }
    }
    while (1) {
        if (info->id == 0xFFFF) {
            break;
        }
        p = data->level;
        bool found = false;
        for (int i = 0; i < LEVEL_NUM; i++, p++) {
            if (p->id == 0xFFFF) {
                break;
            }
            if (p->id == info->id) {
                for (int j = 0; j < 4; j++) {
                    if (p->level[j] < info->level[j]) {
                        p->is_new = 1;
                        p->level[j] = info->level[j];
                    }
                }
                found = true;
                break;
            }
        }
        if (!found) {
            p = data->level;
            for (int i = 0; i < LEVEL_NUM; i++, p++) {
                if (p->id == 0xFFFF) {
                    p->id = info->id;
                    for (int j = 0; j < 4; j++) {
                        p->level[j] = info->level[j];
                    }
                    p->is_new = 1;
                    break;
                }
            }
        }
        info++;
    }
}

void MerchantCharacter::setChar(MERCHANT_INFO* _info, MERCHANT_DATA* _data, PRICE_INFO* sell, PRICE_INFO* buyup, LEVEL_PRICE* level)
{
    info = _info;
    data = _data;
    sell_price = sell;
    buyup_price = buyup;
    level_price = level;
}

Merchant::Merchant(MerchantCharacter* chara)
{
    info = chara->info;
    sell_price = chara->sell_price;
    buyup_price = chara->buyup_price;
    level_price = chara->level_price;
    memset(stock, 0, sizeof(stock));
    memset(level, 0, sizeof(level));
    load(chara->data);
}

void Merchant::save(MERCHANT_DATA* data)
{
    memcpy(data->stock, stock, sizeof(stock));
    memcpy(data->level, level, sizeof(level));
    data->favor = favor;
    data->field_0x301 = field_0x311;
    data->discount = discount;
    data->field_0x303 = field_0x313;
}

void Merchant::load(MERCHANT_DATA* data)
{
    if (data) {
        memcpy(stock, data->stock, sizeof(stock));
        memcpy(level, data->level, sizeof(level));
        favor = data->favor;
        field_0x311 = data->field_0x301;
        discount = data->discount;
        field_0x313 = data->field_0x303;
    }
}

STOCK_INFO* Merchant::stockPtr(u16 id)
{
    STOCK_INFO* p;

    for (p = stock; ; p++) {
        if (p->id == 0xFFFF) {
            return NULL;
        }
        if (id == p->id) {
            break;
        }
    }
    return p;
}

void Merchant::stockAdd(u16 id, int num)
{
    STOCK_INFO* p = stockPtr(id);

    if (p == NULL) {
        if (itemType(id) != ITEM_TYPE_WEAPON) {
            return;
        }
        p = stock;
        for (int i = 0; i < STOCK_NUM; i++, p++) {
            if (p->id == 0xFFFF) {
                p->id = id;
                break;
            }
        }
    }
    addNum(p, num);
}

void Merchant::stockSub(u16 id, int num)
{
    STOCK_INFO* p = stockPtr(id);

    if (p) {
        if (p->num >= num) {
            p->num -= num;
        }
    }
}

/* How much room the bullets of the player need, about. */
static int bulletBoxNum()
{
    int num = ItemMgr.num(0x12);
    num += ItemMgr.num(0x14);
    num += ItemMgr.num(0x16);
    num += ItemMgr.num(0x13);
    num += ItemMgr.num(0x15);
    num += ItemMgr.num(0x05);
    num *= 2;
    num += ItemMgr.num(0x06);
    return num;
}

int Merchant::stockNum(u16 id)
{
    STOCK_INFO* p = stockPtr(id);

    if (itemType(id) == ITEM_TYPE_WEAPON || itemType(id) == ITEM_TYPE_PARTS || id == 0x38 || id == 0x35 || id == 0x6D) {
        return ItemMgr.search(id) == NULL;
    }
    switch (id) {
    case 0xFE:
        if (pG->level < 6) {
            return ItemMgr.num(0xFE) == 0;
        }
        return 0;
    case 0x7D:
        if (ItemMgr.num(0x7F) || ItemMgr.num(0x7E) || ItemMgr.num(0x7D)) {
            return 0;
        }
        return 1;
    case 0x7E:
        if (ItemMgr.num(0x7F) || ItemMgr.num(0x7E)) {
            return 0;
        }
        return 1;
    case 0x7F:
        return ItemMgr.num(0x7F) == 0;
    case 0x05: {
        int num = bulletBoxNum();
        if (num < 4) {
            if (num > 1) {
                return 1;
            }
            return 2;
        }
        return 0;
    }
    }
    if (p == NULL) {
        return 0;
    }
    return p->num;
}

bool Merchant::stockNew(u16 id)
{
    STOCK_INFO* p = stockPtr(id);

    if (p == NULL) {
        return false;
    }
    return p->is_new != 0;
}

bool Merchant::stockNew()
{
    for (STOCK_INFO* p = stock; p->id != 0xFFFF; p++) {
        if (p->is_new) {
            return true;
        }
    }
    return false;
}

LEVEL_INFO* Merchant::levelPtr(u16 id)
{
    LEVEL_INFO* p = level;

    if (id == 0x21) {
        if (!stockPtr(0x21) && !stockPtr(0x40)) {
            return NULL;
        }
    } else {
        if (!stockPtr(id)) {
            return NULL;
        }
    }
    for (; ; p++) {
        if (p->id == 0xFFFF) {
            return NULL;
        }
        if (id == p->id) {
            break;
        }
    }
    return p;
}

bool Merchant::levelNew(u16 id)
{
    LEVEL_INFO* p = levelPtr(id);

    if (p == NULL) {
        return false;
    }
    return p->is_new != 0;
}

bool Merchant::levelNew()
{
    for (LEVEL_INFO* p = level; p->id != 0xFFFF; p++) {
        if (p->is_new) {
            if (p->id == 0x21) {
                if (stockPtr(0x21) || stockPtr(0x40)) {
                    return true;
                }
            } else {
                if (stockPtr(p->id)) {
                    return true;
                }
            }
        }
    }
    return false;
}

int Merchant::levelMax(u16 id, int type)
{
    LEVEL_INFO* p = levelPtr(id);
    s8 max;

    if (p == NULL) {
        max = 1;
    } else {
        max = p->level[type];
    }
    return max;
}

bool Merchant::stockSpecial(u16 id)
{
    if (levelMax(id, 0) > WeaponId2MaxLevel(id, 0) || levelMax(id, 1) > WeaponId2MaxLevel(id, 1)
        || levelMax(id, 2) > WeaponId2MaxLevel(id, 2) || levelMax(id, 3) > WeaponId2MaxLevel(id, 3)) {
        return true;
    }
    return false;
}

bool Merchant::specialTunable(cItem* item)
{
    if (!stockSpecial(item->id)) {
        return false;
    }
    if (item->powerLevel() == WeaponId2MaxLevel(item->id, 0) && item->speedLevel() == WeaponId2MaxLevel(item->id, 1)
        && item->reloadLevel() == WeaponId2MaxLevel(item->id, 2) && item->chargeLevel() == WeaponId2MaxLevel(item->id, 3)) {
        return true;
    }
    return false;
}

bool Merchant::specialTuned(cItem* item)
{
    if (item->powerLevel() > WeaponId2MaxLevel(item->id, 0) || item->speedLevel() > WeaponId2MaxLevel(item->id, 1)
        || item->reloadLevel() > WeaponId2MaxLevel(item->id, 2) || item->chargeLevel() > WeaponId2MaxLevel(item->id, 3)) {
        return true;
    }
    return false;
}

bool Merchant::tunable(cItem* item)
{
    if (item == NULL) {
        return false;
    }
    if (!stockSpecial(item->id)) {
        if (!(item->powerLevel() < levelMax(item->id, 0) || item->speedLevel() < levelMax(item->id, 1)
            || item->reloadLevel() < levelMax(item->id, 2) || item->chargeLevel() < levelMax(item->id, 3))) {
            return false;
        }
    } else {
        if (specialTuned(item) == true) {
            return false;
        }
    }
    return true;
}

void Merchant::makeList()
{
    selling_num = makeSellingList();
    exercise_num = makeExerciseList();
    levelup_num = makeLevelUpList();
}

/* The treasure maps of Ada, each in its rooms. */
static bool isMapRoom(u16 id)
{
    int room;

    switch (id) {
    case 0x10B:
        room = pG->room_no;
        if (room < 0x504) {
            if (room >= 0x500) {
                return true;
            }
        }
        break;
    case 0x10C:
        room = pG->room_no;
        if (room < 0x50C) {
            if (room >= 0x504) {
                return true;
            }
        }
        break;
    case 0x10D:
        room = pG->room_no;
        if (room < 0x511) {
            if (room >= 0x50C) {
                return true;
            }
        }
        break;
    case 0x10E:
        room = pG->room_no;
        if (room < 0x518) {
            if (room >= 0x512) {
                return true;
            }
        }
        break;
    case 0x10F:
        room = pG->room_no;
        if (room < 0x520) {
            if (room >= 0x518) {
                return true;
            }
        }
        break;
    }
    return false;
}

/* Is the thing to be had at this point of the game? */
static bool isSelling(u16 id)
{
    bool ret = true;

    switch (id) {
    case 0x40:
        if (SCF_CK(SCENARIO_FLAG_0D)) {
            ret = Flg_ck(pG->item_flag, 3) == 0;
        } else {
            ret = false;
        }
        break;
    case 0xC5:
        ret = false;
        break;
    case 0xA9:
        if (pG->stage != 1) {
            return false;
        }
        break;
    case 0x54:
        if (pG->stage != 2) {
            return false;
        }
        break;
    case 0x55:
        if (pG->stage != 3) {
            return false;
        }
        break;
    case 0x10B:
    case 0x10C:
    case 0x10D:
    case 0x10E:
    case 0x10F:
        if (!isMapRoom(id)) {
            return false;
        }
        break;
    }
    return ret;
}

inline int priceTblNum()
{
    if (SYS_CK(SYSTEM_FLAG_13)) {
        return g_ada_price_tbl_num;
    }
    return g_item_price_tbl_num;
}

int Merchant::makeSellingList()
{
    PRICE_INFO* price = sell_price;
    u16* list = selling_list;

    for (int i = 0; i < MERCHANT_LIST_NUM; i++) {
        list[i] = 0;
    }
    int n = 0;
    int num = priceTblNum();
    for (int i = 0; i < num; i++, price++) {
        if (isSelling(price->id) && stockPtr(price->id)) {
            list[n++] = i;
        }
    }
    return n;
}

int Merchant::sellingItemNum()
{
    return selling_num;
}

PRICE_INFO* Merchant::sellingItemNo(int no)
{
    return &sell_price[selling_list[no]];
}

PRICE_INFO* Merchant::sellingItemId(u16 id)
{
    for (PRICE_INFO* p = sell_price; p->id != 0xFFFF; p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

/* Does the merchant take the thing? */
static bool isExercise(u16 id)
{
    bool ret = true;

    switch (id) {
    case 0x54:
    case 0x55:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0xA9:
    case 0x10B:
    case 0x10C:
    case 0x10D:
    case 0x10E:
    case 0x10F:
        ret = false;
        break;
    }
    return ret;
}

int Merchant::makeExerciseList()
{
    PRICE_INFO* price = buyup_price;
    u16* list = exercise_list;

    for (int i = 0; i < MERCHANT_LIST_NUM; i++) {
        list[i] = 0;
    }
    int n = 0;
    int num = priceTblNum();
    for (int i = 0; i < num; i++, price++) {
        cItem* item = ItemMgr.search(price->id);
        if (item && isExercise(price->id)) {
            if (itemType(price->id) == ITEM_TYPE_WEAPON) {
                ItemMgr.ordering(price->id);
                if (ItemMgr.order_num > 0) {
                    for (int j = 0; j < ItemMgr.order_num; j++) {
                        list[n++] = ItemMgr.searchAt(ItemMgr.order[j].item);
                    }
                }
            } else {
                list[n++] = ItemMgr.searchAt(item);
            }
        }
    }
    return n;
}

int Merchant::exerciseItemNum()
{
    return exercise_num;
}

cItem* Merchant::exerciseItemPtr(int no)
{
    u16* list = exercise_list;

    return no >= exercise_num ? (cItem*)NULL : ItemMgr.at(list[no]);
}

PRICE_INFO* Merchant::exerciseItemNo(int no)
{
    u16* list = exercise_list;

    return no >= exercise_num ? (PRICE_INFO*)NULL : exerciseItemId(ItemMgr.at(list[no])->id);
}

PRICE_INFO* Merchant::exerciseItemId(u16 id)
{
    for (PRICE_INFO* p = buyup_price; p->id != 0xFFFF; p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

int Merchant::buyupPrice(u16 id, int num)
{
    PRICE_INFO* p = exerciseItemId(id);

    if (p == NULL) {
        return 0;
    }
    int price = p->price;
    int unit = num * 10;
    price = price * unit;
    u8 type = itemType(id);
    if (type == ITEM_TYPE_TREASURE || type == ITEM_TYPE_12) {
        return price * 1.0f;
    }
    if (type != ITEM_TYPE_WEAPON && type != ITEM_TYPE_BULLET && type != ITEM_TYPE_PARTS && type != ITEM_TYPE_GRENADE
        && type != ITEM_TYPE_RECOVER && id != 0xFE) {
        return price * 0.9f;
    }
    return price * 0.5f;
}

int Merchant::buyupPrice(cItem* item, int num)
{
    int price = buyupPrice(item->id, num);

    if (item->id == 0x6D || item->id == 0x34) {
        price = 500000;
    } else if (item->id == 0x53) {
        price = 150000;
    } else if (itemType(item->id) == ITEM_TYPE_WEAPON && num == 1) {
        if (item->id != 0x37 && item->id != 0x41) {
            price += buyupPrice(WeaponId2BulletId(item->id, item->bulletType()), item->bullet_num);
        }
        if (!SYS_CK(SYSTEM_FLAG_13)) {
            for (int type = 0; type < 4; type++) {
                int level = 0;
                switch (type) {
                case 0:
                    level = item->powerLevel();
                    break;
                case 1:
                    level = item->speedLevel();
                    break;
                case 2:
                    level = item->reloadLevel();
                    break;
                case 3:
                    level = item->chargeLevel();
                    break;
                }
                for (int i = 2; i <= level; i++) {
                    price += (int)(levelupPrice(item, type, i) * 0.5f);
                }
            }
        }
    }
    return price;
}

bool Merchant::buyup(cItem* item, int num, int* money)
{
    *money += buyupPrice(item, num);
    stockAdd(item->id, num);
    if (itemType(item->id) == ITEM_TYPE_WEAPON && num == 1) {
        stockAdd(WeaponId2BulletId(item->id, item->bulletType()), item->bullet_num);
    }
    favor += info->buyup_favor;
    favor = favor < 0 ? 0 : (favor > 100 ? 100 : favor);
    return true;
}

int Merchant::sellPrice(u16 id, int num)
{
    PRICE_INFO* p = sellingItemId(id);
    float rate = 1.0f - discount / 100.0f;

    if (p == NULL) {
        return 0;
    }
    int price = p->price;
    int unit = num * 10;
    price = price * unit;
    if (id != 0x40 && id != 0x37 && id != 0x41) {
        if (id == 0x6D || id == 0x34) {
            price = 1000000;
        } else if (id == 0x53) {
            price = 300000;
        } else {
            if (pG->level < 5 && id == 0x7D) {
                price = 12000;
            }
            if (itemType(id) == ITEM_TYPE_WEAPON && num == 1) {
                if (SYS_CK(SYSTEM_FLAG_13)) {
                    int no;
                    int level[4];
                    switch (id) {
                    case 0x30:
                        no = 1;
                        break;
                    case 0x2F:
                        no = 2;
                        break;
                    case 0x47:
                        no = 3;
                        break;
                    case 0x27:
                        no = 6;
                        break;
                    default:
                        no = 0;
                        break;
                    }
                    level[0] = ada_weapon_level[no].power;
                    level[1] = ada_weapon_level[no].speed;
                    level[2] = ada_weapon_level[no].reload;
                    level[3] = ada_weapon_level[no].charge;
                    u16 bullet = WeaponId2BulletId(id, 0);
                    price += sellPrice(bullet, WeaponId2ChargeNum(id, level[3]));
                } else {
                    u16 bullet = WeaponId2BulletId(id, 0);
                    int bullet_num = WeaponId2ChargeNum(id, 1);
                    p = exerciseItemId(bullet);
                    if (p) {
                        int one = p->price;
                        int unit = bullet_num * 10;
                        price += one * unit;
                    }
                }
            }
        }
    }
    return price * rate;
}

int Merchant::sellUnit(u16 id)
{
    PRICE_INFO* p = sellingItemId(id);

    if (p == NULL) {
        return 0;
    }
    return p->unit;
}

bool Merchant::sell(u16 id, int num, int* money)
{
    int price = sellPrice(id, num);
    int amount = price * 0.02f;

    if (*money < price) {
        return false;
    }
    if (id == 0x40) {
        Flg_on(pG->item_flag, 3);
    }
    *money -= price;
    stockSub(id, num);
    if (itemType(id) == ITEM_TYPE_WEAPON && num) {
        u16 bullet = WeaponId2BulletId(id, 0);
        stockSub(bullet, WeaponId2ChargeNum(id, 1));
    }
    if (amount >= info->big_sell) {
        favor += info->big_sell_favor;
    } else {
        favor += info->sell_favor;
    }
    favor = favor < 0 ? 0 : (favor > 100 ? 100 : favor);
    discount = 0;
    return true;
}

int Merchant::makeLevelUpList()
{
    u16* list = levelup_list;

    for (int i = 0; i < MERCHANT_LIST_NUM; i++) {
        list[i] = 0;
    }
    int n = 0;
    for (int i = 0; i < g_item_order_num; i++) {
        LEVEL_INFO* p = levelPtr(g_item_order[i]);
        if (p) {
            ItemMgr.ordering(p->id);
            if (ItemMgr.order_num > 0) {
                for (int j = 0; j < ItemMgr.order_num; j++) {
                    list[n++] = ItemMgr.searchAt(ItemMgr.order[j].item);
                }
            } else {
                list[n++] = p->id | 0x8000;
            }
        }
    }
    return n;
}

int Merchant::levelupItemNum()
{
    return levelup_num;
}

cItem* Merchant::levelupItemPtr(int no)
{
    u16* list = levelup_list;

    if (no < levelup_num) {
        if (!(list[no] & 0x8000)) {
            return ItemMgr.at(list[no]);
        }
    }
    return NULL;
}

LEVEL_INFO* Merchant::levelupItemNo(int no)
{
    u16* list = levelup_list;

    if (no < levelup_num) {
        if (!(list[no] & 0x8000)) {
            return levelupItemId(ItemMgr.at(list[no])->id);
        }
        return levelupItemId(list[no] & 0x7FFF);
    }
    return NULL;
}

LEVEL_INFO* Merchant::levelupItemId(u16 id)
{
    for (LEVEL_INFO* p = level; p->id != 0xFFFF; p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

LEVEL_PRICE* Merchant::levelupItemPrice(u16 id)
{
    for (LEVEL_PRICE* p = level_price; p->id != 0xFFFF; p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

int Merchant::levelupPrice(u16 id, int type, int level)
{
    LEVEL_INFO* p = levelPtr(id);
    LEVEL_PRICE* tbl = levelupItemPrice(id);
    int price = 0;

    if (p && p->level[type] >= level && tbl) {
        switch (type) {
        case 0:
            price = tbl->power[level - 2];
            break;
        case 1:
            price = tbl->speed[level - 2];
            break;
        case 2:
            price = tbl->reload[level - 2];
            break;
        case 3:
            price = tbl->charge[level - 2];
            break;
        }
    }
    return price * 10;
}

int Merchant::levelupPrice(cItem* item, int type, int level)
{
    return levelupPrice(item->id, type, level);
}
