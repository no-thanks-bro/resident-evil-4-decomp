/* 82.6%, class flow, 299 instructions against 297. With `u32 module; u32 module_size; module = 0; module_size = 0;` (declared size first)
   addr goes to the stack as in the game, then only size (game s7, ours fp) and mode (game fp, ours s7) are exchanged and the first switch loads `no`
   always into a0 (the game: a0 and a1 in turn, two spill registers).
   In the game all "return false" of the loops are one block behind the third loop; ours jump to the end of the function.
   Tried: the loop as an inline function (two forms), for (;;), int as return type. Next: what makes "return false" a block of its own (a result
   variable, a goto), then the priority of size. */
static bool readEmFile(MODULE_DAT* p, u32 no, u32 addr, u32 size)
{
    DVD_READINFO info;
    u32 file_size;
    u32 module_size = 0;
    u32 module = 0;
    EMD_READ_SET* set;
    int req;
    int ret;
    u32 data;

    switch (pG->field_0x7eea) {
    case 0:
    case 1:
    default:
        set = &EmFileTbl[no];
        break;
    case 3:
    case 5:
        set = &EmFileTbl_Wesker[no];
        break;
    case 2:
        set = &EmFileTbl_Ada[no];
        break;
    case 4:
        set = &EmFileTbl_Klauser[no];
        break;
    }
    if (set->dat == 0) {
        return false;
    }
    u32 mode = pG->r_no == 2 ? 0x100 : 1;
    int file = GetFnoLowCheck(set);
    if (isSndFile(file)) {
        req = DvdRead(file - 1, 0, 0, 0, 0, mode | 0x8000, SOURCE_FILE, 0x437);
        while ((ret = Dvd.ReadCheck(req, &info)) != 1) {
            if (ret < 0) {
                return false;
            }
            if (SceSys.checkCTaskRange() == true) {
                SceSys.field_0x73 = 1;
                SceSleep(1);
                SceSys.field_0x73 = 0;
            } else {
                TaskSleep(1);
            }
        }
    }
    if (Dvd.FileExistCheck(file, &file_size) < 0) {
        return false;
    }
    if (addr == 0) {
        req = DvdRead(file, 0, 0, 0, 0, mode | 4, SOURCE_FILE, 0x48F);
    } else {
        req = DvdRead(file, PL_DATA_ADDR, 0, 0, 0, mode, SOURCE_FILE, 0x496);
    }
    while ((ret = Dvd.ReadCheck(req, &info)) != 1) {
        if (ret < 0) {
            return false;
        }
        if (SceSys.checkCTaskRange() == true) {
            SceSys.field_0x73 = 1;
            SceSleep(1);
            SceSys.field_0x73 = 0;
        } else {
            TaskSleep(1);
        }
    }
    file_size = info.size[0];
    if (addr == 0) {
        data = info.addr[0];
        p->flag |= MODULE_DATA_ALLOC;
        if (file_size < size) {
            u32 old = data;
            Mem_free((void*)old);
            data = (u32)mem_alloc(size, NULL, 0, true, 13, 16);
            if (data != old) {
                return false;
            }
        } else {
            size = file_size;
        }
    } else {
        size = file_size;
        data = addr;
        p->flag &= ~MODULE_DATA_ALLOC;
    }
    if (set->rel) {
        if (addr == 0) {
            req = DvdRead(file + 2, 0, 0, 0, 0, mode | 8, SOURCE_FILE, 0x51F);
        } else {
            module = (int)(data + size + 0x7F) & ~0x7F;
            req = DvdRead(file + 2, module, 0, 0, 0, mode, SOURCE_FILE, 0x523);
        }
        while ((ret = Dvd.ReadCheck(req, &module_size, NULL, &module)) != 1) {
            if (ret < 0) {
                return false;
            }
            if (SceSys.checkCTaskRange() == true) {
                SceSys.field_0x73 = 1;
                SceSleep(1);
                SceSys.field_0x73 = 0;
            } else {
                TaskSleep(1);
            }
        }
        if (addr == 0) {
            p->flag |= MODULE_ALLOC;
        } else {
            p->flag &= ~MODULE_ALLOC;
        }
    }
    p->module_size = module_size;
    p->no = no;
    p->data = (u32*)data;
    p->data_size = size;
    p->module = (OSModuleHeader*)module;
    if (pG->r_no == 3) {
        bool on = SYS_CK(SYSTEM_FLAG_15) != 0;
        if (!on) {
            SYS_ON(SYSTEM_FLAG_15);
        }
        while (TaskStatus(4)) {
            TaskSleep(1);
        }
        if (!on) {
            SYS_OFF(SYSTEM_FLAG_15);
        }
    }
    return true;
}
