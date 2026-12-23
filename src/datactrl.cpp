/* The files that move between the disc, main memory and the memory of the sound processor. */
#include "datactrl.h"
#include "debug.h"
#include "dvd.h"
#include "libc.h"
#include "main_mem.h"
#include "ps2snd.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/datactrl.cpp"

cDataCtrl DC;

inline void cDataUnit::setName(const char* file)
{
    if (file) {
        if (strlen(file) >= DATA_NAME_SIZE) {
            HALT(57);
        }
        strcpy(name, file);
    } else {
        name[0] = 0;
    }
}

void cDataUnit::setCommand(DATA_COMMAND no, void* to, u8 how)
{
    command = no;
    to_addr = (u32)to;
    mode = how;
    if (mode || DC.stop != true) {
        checkCommand();
    }
}

DATA_COMMAND cDataUnit::getCommand()
{
    return command;
}

void cDataUnit::setCondition(DATA_CONDITION no)
{
    condition = no;
}

DATA_CONDITION cDataUnit::getCondition()
{
    return condition;
}

void cDataUnit::checkMallocRelease()
{
    if (be_flag & DATA_BE_ALLOC) {
        Mem_free_h(alloc_addr, heap);
        be_flag &= ~DATA_BE_ALLOC;
    }
}

void cDataUnit::setMallocInfo(bool on, void* p)
{
    if (isMalloc()) {
        checkMallocRelease();
    }
    if (on == true) {
        be_flag |= DATA_BE_ALLOC;
    } else {
        be_flag &= ~DATA_BE_ALLOC;
    }
    alloc_addr = p;
    heap = MemGetCurrentHeap();
}

void cDataUnit::fixMramAddr(void* p)
{
    fix_addr = (u32)p;
}

bool cDataUnit::isUseOk()
{
    if (condition == DATA_CONDITION_NONE && command == DATA_COMMAND_NONE) {
        error = DATA_ERROR_NO_COMMAND;
        return false;
    }
    return getCondition() == DATA_CONDITION_ON_MRAM;
}

bool cDataUnit::waitUseOk()
{
    if (condition == DATA_CONDITION_NONE && command == DATA_COMMAND_NONE) {
        error = DATA_ERROR_NO_COMMAND;
        return false;
    }
    while (!isUseOk()) {
        wait = 1;
        checkCondition();
        if (getCondition() == DATA_CONDITION_ON_ARAM) {
            checkCommand();
        }
        if (error) {
            return false;
        }
    }
    return true;
}

bool cDataUnit::isLoadOk()
{
    if (condition == DATA_CONDITION_NONE && command == DATA_COMMAND_NONE) {
        error = DATA_ERROR_NO_COMMAND;
        return false;
    }
    if (condition == DATA_CONDITION_ON_MRAM || condition == DATA_CONDITION_ON_ARAM) {
        return true;
    }
    return false;
}

bool cDataUnit::waitLoadOk()
{
    if (condition == DATA_CONDITION_NONE && command == DATA_COMMAND_NONE) {
        error = DATA_ERROR_NO_COMMAND;
        return false;
    }
    while (!isLoadOk()) {
        wait = 1;
        checkCondition();
        if (error) {
            return false;
        }
    }
    return true;
}

void cDataUnit::setLoadToMram()
{
    switch (condition) {
    case DATA_CONDITION_NONE:
        if (fix_addr == 0) {
            if (to_addr == 0) {
                dest_addr = (u32)mem_alloc(size, NULL, 0, true, 13, 16);
                if (dest_addr == 0) {
                    error = DATA_ERROR_NO_MRAM;
                    break;
                }
                setMallocInfo(true, (void*)dest_addr);
            } else {
                dest_addr = to_addr;
                setMallocInfo(false, NULL);
            }
        } else {
            dest_addr = fix_addr;
            setMallocInfo(false, NULL);
        }
        request = DvdReadN(name, dest_addr, 0, 0, 0, mode, SOURCE_FILE, 222);
        if (request >= 0) {
            command = DATA_COMMAND_NONE;
            condition = DATA_CONDITION_LOAD_TO_MRAM;
            if (mode == 1) {
                checkLoadToMram();
            }
        } else {
            error = DATA_ERROR_DVD;
            checkMallocRelease();
        }
        break;
    case DATA_CONDITION_ON_MRAM:
        if (fix_addr == 0) {
            if (to_addr && to_addr != addr) {
                checkMallocRelease();
                memcpy((void*)to_addr, (void*)addr, size);
                addr = to_addr;
                DCFlushRange((void*)to_addr, size);
            }
        } else if (fix_addr != addr) {
            checkMallocRelease();
            memcpy((void*)fix_addr, (void*)addr, size);
            addr = fix_addr;
            DCFlushRange((void*)to_addr, size);
        }
        command = DATA_COMMAND_NONE;
        break;
    case DATA_CONDITION_ON_ARAM:
        if (fix_addr == 0) {
            if (to_addr == 0) {
                dest_addr = (u32)mem_alloc(size, NULL, 0, true, 13, 16);
                if (dest_addr == 0) {
                    error = DATA_ERROR_NO_MRAM;
                    break;
                }
                setMallocInfo(true, (void*)dest_addr);
            } else {
                dest_addr = to_addr;
                setMallocInfo(false, NULL);
            }
        } else {
            dest_addr = fix_addr;
            setMallocInfo(false, NULL);
        }
        request = Aram.DmaTransReq(1, addr, dest_addr, size, mode);
        if (request >= 0) {
            condition = DATA_CONDITION_ARAM_TO_MRAM;
            command = DATA_COMMAND_NONE;
            if (mode == 1) {
                checkAramToMram();
            }
        } else {
            error = DATA_ERROR_ARAM_DMA;
            checkMallocRelease();
        }
        break;
    case DATA_CONDITION_LOAD_TO_MRAM:
    case DATA_CONDITION_LOAD_TO_ARAM:
    case DATA_CONDITION_ARAM_TO_MRAM:
    case DATA_CONDITION_MRAM_TO_ARAM:
    case DATA_CONDITION_ARAM_TO_ARAM:
    case DATA_CONDITION_MRAM_TO_MRAM:
        break;
    }
}

void cDataUnit::setLoadToAram()
{
    switch (condition) {
    case DATA_CONDITION_NONE:
        if (to_addr == 0) {
            dest_addr = DC.getAramFree(size);
            if (dest_addr == 0) {
                error = DATA_ERROR_NO_ARAM;
                break;
            }
        } else {
            dest_addr = to_addr;
        }
        request = DvdReadN(name, 0, dest_addr, 0, 0, mode | 8, SOURCE_FILE, 368);
        if (request >= 0) {
            condition = DATA_CONDITION_LOAD_TO_ARAM;
            command = DATA_COMMAND_NONE;
            if (mode == 1) {
                checkLoadToAram();
            }
        } else {
            error = DATA_ERROR_DVD;
            checkMallocRelease();
        }
        break;
    case DATA_CONDITION_ON_MRAM:
        if (to_addr == 0) {
            dest_addr = DC.getAramFree(size);
            if (dest_addr == 0) {
                error = DATA_ERROR_NO_ARAM;
                break;
            }
        } else {
            dest_addr = to_addr;
        }
        request = Aram.DmaTransReq(0, addr, dest_addr, size, mode);
        if (request >= 0) {
            condition = DATA_CONDITION_MRAM_TO_ARAM;
            command = DATA_COMMAND_NONE;
            if (mode == 1) {
                checkMramToAram();
            }
        } else {
            error = DATA_ERROR_ARAM_DMA;
            checkMallocRelease();
        }
        break;
    case DATA_CONDITION_ON_ARAM:
        if (to_addr && to_addr != addr) {
            dest_addr = (u32)mem_alloc(size, NULL, 0, false, 13, 16);
            if (dest_addr) {
                setMallocInfo(true, (void*)dest_addr);
                request = Aram.DmaTransReq(1, addr, dest_addr, size, mode);
                if (request >= 0) {
                    condition = DATA_CONDITION_ARAM_TO_ARAM;
                    command = DATA_COMMAND_NONE;
                } else {
                    error = DATA_ERROR_ARAM_DMA;
                    checkMallocRelease();
                }
            } else {
                setClear();
                setCommand(DATA_COMMAND_LOAD_TO_ARAM, NULL, 0);
            }
        }
        break;
    case DATA_CONDITION_LOAD_TO_MRAM:
    case DATA_CONDITION_LOAD_TO_ARAM:
    case DATA_CONDITION_ARAM_TO_MRAM:
    case DATA_CONDITION_MRAM_TO_ARAM:
    case DATA_CONDITION_ARAM_TO_ARAM:
    case DATA_CONDITION_MRAM_TO_MRAM:
        break;
    }
}

bool cDataUnit::setClear()
{
    command = DATA_COMMAND_NONE;
    switch (condition) {
    case DATA_CONDITION_ARAM_TO_MRAM:
    case DATA_CONDITION_MRAM_TO_ARAM:
    case DATA_CONDITION_ARAM_TO_ARAM:
        do { /* FAKE: the loop only gives the order of the instructions */
            Aram.DmaCancel(request);
        } while (0);
        checkMallocRelease();
        addr = 0;
        dest_addr = 0;
        condition = DATA_CONDITION_NONE;
        break;
    case DATA_CONDITION_LOAD_TO_MRAM:
    case DATA_CONDITION_LOAD_TO_ARAM:
        Dvd.ReadCancel(request, 0x40);
        Dvd.ReadCheck(request, NULL, NULL, NULL);
    case DATA_CONDITION_NONE:
    case DATA_CONDITION_ON_MRAM:
    case DATA_CONDITION_ON_ARAM:
    case DATA_CONDITION_MRAM_TO_MRAM:
        checkMallocRelease();
        addr = 0;
        dest_addr = 0;
        condition = DATA_CONDITION_NONE;
        break;
    }
    return true;
}

bool cDataUnit::setDelete()
{
    setClear();
    size = 0;
    be_flag &= ~DATA_BE_ALIVE;
    return true;
}

void cDataUnit::checkLoadToMram()
{
    if (wait == 1) {
        Dvd.ReadNblk2Blk(request);
        wait = 0;
    }
    int ret = Dvd.ReadCheck(request, NULL, NULL, NULL);
    if (ret > 0) {
        condition = DATA_CONDITION_ON_MRAM;
        addr = dest_addr;
    } else if (ret < 0) {
        error = DATA_ERROR_DVD;
        checkMallocRelease();
    }
}

void cDataUnit::checkLoadToAram()
{
    if (wait == 1) {
        Dvd.ReadNblk2Blk(request);
        wait = 0;
    }
    int ret = Dvd.ReadCheck(request, NULL, NULL, NULL);
    if (ret > 0) {
        condition = DATA_CONDITION_ON_ARAM;
        addr = dest_addr;
    } else if (ret < 0) {
        error = DATA_ERROR_DVD;
        checkMallocRelease();
    }
}

void cDataUnit::checkAramToMram()
{
    bool end = false;

    if (wait == 1) {
        while (Aram.TransCheck(request) != 1) {
        }
        wait = 0;
        end = true;
    }
    if (Aram.TransCheck(request) == 1 || end == true) {
        condition = DATA_CONDITION_ON_MRAM;
        addr = dest_addr;
    }
}

void cDataUnit::checkMramToAram()
{
    bool end = false;

    if (wait == 1) {
        while (Aram.TransCheck(request) != 1) {
        }
        wait = 0;
        end = true;
    }
    if (Aram.TransCheck(request) == 1 || end == true) {
        checkMallocRelease();
        condition = DATA_CONDITION_ON_ARAM;
        addr = dest_addr;
    }
}

void cDataUnit::checkAramToAram()
{
    bool end = false;

    if (wait == 1) {
        while (Aram.TransCheck(request) != 1) {
        }
        wait = 0;
        end = true;
    }
    if (Aram.TransCheck(request) == 1 || end == true) {
        addr = dest_addr;
        request = Aram.DmaTransReq(0, addr, to_addr, size, mode);
        dest_addr = to_addr;
        if (request >= 0) {
            condition = DATA_CONDITION_MRAM_TO_ARAM;
        } else {
            error = DATA_ERROR_ARAM_DMA;
            checkMallocRelease();
        }
    }
}

void cDataUnit::checkMramToMram()
{
}

void cDataUnit::checkCommand()
{
    switch (getCommand()) {
    case DATA_COMMAND_NONE:
        break;
    case DATA_COMMAND_LOAD_TO_MRAM:
        setLoadToMram();
        break;
    case DATA_COMMAND_LOAD_TO_ARAM:
        setLoadToAram();
        break;
    case DATA_COMMAND_CLEAR:
        setClear();
        break;
    case DATA_COMMAND_DELETE:
        setDelete();
        break;
    }
}

void cDataUnit::checkCondition()
{
    switch (getCondition()) {
    case DATA_CONDITION_NONE:
        break;
    case DATA_CONDITION_LOAD_TO_MRAM:
        checkLoadToMram();
        break;
    case DATA_CONDITION_LOAD_TO_ARAM:
        checkLoadToAram();
        break;
    case DATA_CONDITION_ARAM_TO_MRAM:
        checkAramToMram();
        break;
    case DATA_CONDITION_MRAM_TO_ARAM:
        checkMramToAram();
        break;
    case DATA_CONDITION_ARAM_TO_ARAM:
        checkAramToAram();
        break;
    case DATA_CONDITION_MRAM_TO_MRAM:
        checkMramToMram();
        break;
    }
}

struct ARAM_AREA {
    u32 addr;
    u32 size;
};

/* Returns the first gap between the data that is large enough. */
u32 cDataCtrl::getAramFree(u32 bytes)
{
    ARAM_AREA list[DATA_UNIT_NUM];
    int num = 0;
    u32 start, length;
    int i;

    for (i = 0; i < DATA_UNIT_NUM; i++) {
        cDataUnit* p = &unit[i];
        if (p->isUsed()) {
            switch (p->getCondition()) {
            case DATA_CONDITION_ARAM_TO_ARAM:
                start = p->to_addr;
                length = p->size;
                list[num].addr = start;
                list[num].size = length;
                num++;
            case DATA_CONDITION_ON_ARAM:
            case DATA_CONDITION_ARAM_TO_MRAM:
                start = p->addr;
                length = p->size;
                list[num].addr = start;
                list[num].size = length;
                num++;
                break;
            case DATA_CONDITION_LOAD_TO_ARAM:
            case DATA_CONDITION_MRAM_TO_ARAM:
                start = p->dest_addr;
                length = p->size;
                list[num].addr = start;
                list[num].size = length;
                num++;
                break;
            case DATA_CONDITION_NONE:
            case DATA_CONDITION_LOAD_TO_MRAM:
            case DATA_CONDITION_ON_MRAM:
            case DATA_CONDITION_MRAM_TO_MRAM:
                break;
            }
        }
    }
    if (num) {
        for (i = 0; i < num - 1; i++) {
            for (int j = i; j < num; j++) {
                if (list[i].addr > list[j].addr) {
                    ARAM_AREA tmp = list[j];
                    list[j] = list[i];
                    list[i] = tmp;
                }
            }
        }
        u32 free = ARAM_FREE_BASE;
        for (i = 0; i < num; i++) {
            if ((int)(list[i].addr - free) >= (int)bytes) {
                return free;
            }
            free = list[i].addr + list[i].size;
        }
        aram_end = free + bytes;
        return free;
    }
    return ARAM_FREE_BASE;
}

void cDataCtrl::init()
{
    initDataUnit();
}

void cDataCtrl::initDataUnit()
{
    aram_end = ARAM_FREE_BASE;
    setAramSort(true);
    active = true;
    for (u32 i = 0; i < DATA_UNIT_NUM; i++) {
        memset(&unit[i], 0, sizeof(cDataUnit));
        unit[i].be_flag &= ~DATA_BE_ALIVE;
        unit[i].setCondition(DATA_CONDITION_NONE);
        unit[i].setCommand(DATA_COMMAND_NONE, NULL, 0);
        unit[i].error = DATA_ERROR_NONE;
        unit[i].fixMramAddr(NULL);
    }
}

void cDataCtrl::deleteAll()
{
    for (u32 i = 0; i < DATA_UNIT_NUM; i++) {
        unit[i].setDelete();
    }
}

cDataUnit* cDataCtrl::setData(const char* file)
{
    u32 size;

    if (Dvd.FileExistCheck(file, &size) < 0) {
        return NULL;
    }
    cDataUnit* p = getNewUnit();
    if (p) {
        p->size = size;
        p->setName(file);
    }
    return p;
}

cDataUnit* cDataCtrl::getNewUnit()
{
    for (u32 i = 0; i < DATA_UNIT_NUM; i++) {
        cDataUnit* p = &unit[i];
        if (!p->isUsed()) {
            p->be_flag |= DATA_BE_ALIVE;
            p->setCondition(DATA_CONDITION_NONE);
            p->setCommand(DATA_COMMAND_NONE, NULL, 0);
            p->error = DATA_ERROR_NONE;
            p->size = 0;
            p->name[0] = 0;
            p->addr = 0;
            return p;
        }
    }
    return NULL;
}

void cDataCtrl::setAramSort(bool on)
{
    aram_sort = on;
}

/* Closes the first gap between the data. Returns true when something has to be moved. */
bool cDataCtrl::checkAramSort()
{
    cDataUnit* list[DATA_UNIT_NUM];
    int i;
    u8 num;

    if (!aram_sort) {
        return false;
    }
    num = 0;
    for (i = 0; i < DATA_UNIT_NUM; i++) {
        cDataUnit* p = &unit[i];
        if (p->isUsed()) {
            if (p->getCommand()) {
                return false;
            }
            switch (p->getCondition()) {
            case DATA_CONDITION_ON_ARAM:
                list[num] = p;
                num++;
                break;
            case DATA_CONDITION_LOAD_TO_ARAM:
            case DATA_CONDITION_ARAM_TO_MRAM:
            case DATA_CONDITION_MRAM_TO_ARAM:
            case DATA_CONDITION_ARAM_TO_ARAM:
                return false;
            case DATA_CONDITION_NONE:
            case DATA_CONDITION_LOAD_TO_MRAM:
            case DATA_CONDITION_ON_MRAM:
            case DATA_CONDITION_MRAM_TO_MRAM:
                break;
            }
        }
    }
    if (num) {
        for (i = 0; i < num - 1; i++) {
            for (int j = i; j < num; j++) {
                if (list[i]->addr > list[j]->addr) {
                    cDataUnit* tmp = list[j];
                    list[j] = list[i];
                    list[i] = tmp;
                }
            }
        }
        u32 end = ARAM_FREE_BASE;
        for (i = 0; i < num; i++) {
            if (list[i]->addr > end) {
                list[i]->setCommand(DATA_COMMAND_LOAD_TO_ARAM, (void*)end, 0);
                list[i]->setLoadToAram();
                return true;
            }
            end += list[i]->size;
        }
        aram_end = end;
    }
    return false;
}

void cDataCtrl::check()
{
    if (active && stop != true) {
        while (checkAramSort() == true) {
        }
        for (int i = 0; i < DATA_UNIT_NUM; i++) {
            if (unit[i].isUsed()) {
                unit[i].error = DATA_ERROR_NONE;
                unit[i].checkCommand();
                unit[i].checkCondition();
            }
        }
    }
}
