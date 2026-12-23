#ifndef SS_LIB_H
#define SS_LIB_H

#include "types.h"
#include "main_mem.h"
#include "vec.h"

struct SUB_SCREEN;

/* A state of a screen; its children are the states that can follow. */
template <class T> class Widget {
public:
    int num;                         /* 0x00: of the children */
    Widget<T>** child;               /* 0x04 */
    Widget<T>* next;                 /* 0x08: the state of the next frame */

    Widget(int n)
    {
        next = this;
        num = n;
        child = (Widget<T>**)mem_alloc(n * sizeof(Widget<T>*), NULL, 0, true, 13, 16);
        for (int i = 0; i < num; i++) {
            child[i] = NULL;
        }
    }
    virtual ~Widget() { Mem_free(child); }
    virtual void init(T*) {}
    virtual void quit(T*) {}
    virtual void move(T*) {}

    void setChild(int no, Widget<T>* widget)
    {
        if (no < num) {
            child[no] = widget;
        }
    }
    /* One frame of the state; returns the one for the next frame. */
    Widget<T>* exec(T* wk)
    {
        move(wk);
        return next;
    }
    void change(int no, T* wk)
    {
        if (child[no]) {
            quit(wk);
            next = child[no];
            next->init(wk);
            next->next = next;
        }
    }
};

/* A state of the sub screens. */
class SWidget : public Widget<SUB_SCREEN> {
public:
    SWidget(int n) : Widget<SUB_SCREEN>(n) {}
};

void ss_Draw_tpl(u32, int, int, int, int, int, int, u16, u16);
void ss_Draw_line3d(const tagVec&, const tagVec&, u32, int, u32, u32, u16, u16);
void ss_Draw_tile3d(const tagVec&, const tagVec&, const tagVec&, const tagVec&, u32, int, u32, u16, u16);
void clearZbuffer(int*);

#endif
