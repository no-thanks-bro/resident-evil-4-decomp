#ifndef MOVIE_BROWSER_H
#define MOVIE_BROWSER_H

#include "types.h"

class Event;

/* The screen of the room 0x51F where one can see the films and scenes again */
class MovieBrowser {
public:
    u32* data;                       /* 0x00: the file id51f.dat */
    u32 r_no;                        /* 0x04 */
    int category;                    /* 0x08: 0 to 5, 6 = leave */
    int list_no;                     /* 0x0C: the scene the cursor is on */
    int cursor_x;                    /* 0x10 */
    int cursor_y;                    /* 0x14 */
    int top;                         /* 0x18: the first row that is seen */

    MovieBrowser();
    ~MovieBrowser();
    void read();
    void room_init();
    void init();
    int move();
    void quit();
};

int GetMovieBrowserListNo(int, int);
void MovieBrowserExec(int);
void MovieBrowser_Evt_R317S00_Func(Event*, u32);
void MovieBrowser_Evt_R317S03_Func(Event*, u32);
void MovieBrowser_Evt_R10bS10_Func(Event*, u32);
void MovieBrowser_Evt_R209S00_Func(Event*, u32);
void MovieBrowser_Evt_R320S00_Func(Event*, u32);
void MovieBrowser_Evt_R320S01_Func(Event*, u32);

#endif
