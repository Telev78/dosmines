#ifndef COMMON_H
#define COMMON_H

enum Difficulty
{
    BEGINNER,
    INTERMEDIATE,
    ADVANCED
};

enum GameState
{
    STATE_MENU,
    STATE_PLAYING,
    STATE_WON,
    STATE_LOST
};

/* Textes independants de la langue (les autres sont dans lang.cpp) */
const char *const STR_CREDIT_LEFT = "v1.7.0 - (c) 2026 Telev";
const char *const STR_CREDIT_RIGHT = "Sprites: Black Squirrel";
const char *const STR_ERR_SEPARATOR = "=======================================================";

#endif
