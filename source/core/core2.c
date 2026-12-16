#include "core2.h"

int capt_x = 0;
int capt_y = 0;

void MovePlayer(int dx, int dy)
{
    capt_x += dx;
    capt_y += dy;
}