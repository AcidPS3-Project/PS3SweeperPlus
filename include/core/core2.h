#ifndef CORE2_H
#define CORE2_H

extern int capt_x;
extern int capt_y;

extern int spellcards;
extern int lives_bh;
extern int score_bh;

extern int vessel_hp;
extern int vessel_x;
extern int vessel_y;
extern int vessel_spellcard;

extern int diag_x;
extern int diag_y;
extern int diag_capt;
extern int diag_fit;
extern int diag_char;

void MovePlayer(int dx, int dy);

#endif