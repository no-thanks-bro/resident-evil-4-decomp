#ifndef ST3_H
#define ST3_H

/* The clock that runs while the island blows up. */
void st3_setCountDownTimer(int);
int st3_getCountDownTimer();
void st3_startCountDown();
void st3_checkCountDown();
void st3_dieDemoEvent();
void st3_endCountDown();
void st3_frameOutCountDown();

#endif
