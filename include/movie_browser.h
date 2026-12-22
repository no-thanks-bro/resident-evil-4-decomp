#ifndef MOVIE_BROWSER_H
#define MOVIE_BROWSER_H

#include "types.h"

class Event;

int GetMovieBrowserListNo(int, int);
void MovieBrowserExec(int);
void MovieBrowser_Evt_R317S00_Func(Event*, u32);
void MovieBrowser_Evt_R317S03_Func(Event*, u32);
void MovieBrowser_Evt_R10bS10_Func(Event*, u32);
void MovieBrowser_Evt_R209S00_Func(Event*, u32);
void MovieBrowser_Evt_R320S00_Func(Event*, u32);
void MovieBrowser_Evt_R320S01_Func(Event*, u32);

#endif
