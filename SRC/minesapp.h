#ifndef MINESAPP_H
#define MINESAPP_H

#include <time.h>
#include "common.h"
#include "mouse.h"
#include "video.h"
#include "board.h"
#include "scores.h"
#include "lang.h"

class MinesApp
{
    Video v;
    Mouse m;
    Board b;
    ScoreManager scores;
    GameState state;

    int gridX, gridY;
    int boardWidthPx, boardHeightPx;
    int headerX, headerY, headerW, headerH;
    int emojiX, emojiY;
    int mineCounterX, timerCounterX, counterY;

    time_t gameStartTime;
    int elapsedSeconds;
    int emojiState;
    int questionMarksEnabled;

    void renderDirtyCells();
    int menu();
    int play(Difficulty d); /* 0 = retour au menu, 1 = rejouer */
    void showHighScores();
    void promptNewRecord(Difficulty d, int seconds);
    void computeLayout();
    void drawFullInterface(int isInitial = 0);
    void drawHeader();
    void drawGrid();
    void drawEmptyGrid();
    void drawSingleCell(int gx, int gy, int isDepressed = 0);

public:
    MinesApp();
    void run(const char *exePath);
};

#endif
