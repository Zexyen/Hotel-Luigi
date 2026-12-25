/* The Xbox buttons as coloured pictures, built in from art/. */
#pragma once
#include <stdint.h>
/* the Pro Controller's buttons in nnpad.h's order: 0 A, 1 B, 2 X, 3 Y, ... 15 DOWN */
enum { RB_A = 0, RB_B, RB_X, RB_Y, RB_STICK_L, RB_STICK_R, RB_L, RB_R, RB_ZL, RB_ZR, RB_PLUS, RB_MINUS, RB_LEFT, RB_UP, RB_RIGHT, RB_DOWN };
static inline int rb_physical_of(const uint8_t r[16], int b) { return b >= 0 && b < 16 ? r[b] : b; }      /* the pad's button for the game's button b */
/* the picture of physical button p of the Pro Controller (RB_*); by_letter as nnpad_prompts_by_letter */
int xbox_art_button(int p, int by_letter);      /* p: 0..15 */
/* the part of picture `art` that has ink, in its side */
void xbox_art_ink(int art, float *w, float *h);
/* picture `art` over an RGBA image w wide and h high: the middle of its ink at cx, cy, its side `side` texels long */
void xbox_art_draw(uint8_t *rgba, int w, int h, int art, float cx, float cy, float side);
