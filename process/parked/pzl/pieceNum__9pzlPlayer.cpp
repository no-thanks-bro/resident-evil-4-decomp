/* 81.3% [regs]: same 16 instructions, but piece_num is loaded to $v0 in the game (`lbu v0; beqz; daddu a2,v0`), here to $v1.
   Tried (50 forms): pointer or index, order and types of num and i, return types, isFree() with two returns, the count in a
   variable, while / for(;;) / counting down, `continue`, a second variable for the result.
   Idea: num must not want $v0, e.g. the result is given out in another way than by a plain `return num;`. */
int pzlPlayer::pieceNum()
{
    int num = 0;

    for (int i = 0; i < piece_num; i++) {
        if (!piece[i].isFree()) {
            num++;
        }
    }
    return num;
}
