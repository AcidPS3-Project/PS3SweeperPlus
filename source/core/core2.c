#include "core2.h"

int capt_x = 0;
int capt_y = 0;

int spellcards = 0;
int lives_bh = 0;
int score_bh = 0;

int vessel_hp = 0;
int vessel_x = 0;
int vessel_y = 0;
int vessel_spellcard = 0;

void MovePlayer(int dx, int dy)
{
    capt_x += dx;
    capt_y += dy;
}