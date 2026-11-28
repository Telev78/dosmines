#ifndef LANG_H
#define LANG_H

/* Langues supportees (l'ordre = ordre de rotation de la touche L) */
enum Lang
{
    LANG_EN,
    LANG_FR,
    LANG_DE,
    LANG_COUNT
};

/* Identifiants des chaines. L'ordre doit etre identique dans les 3 tableaux
   de lang.cpp. Toute chaine absente d'une langue retombe sur l'anglais. */
enum StrId
{
    /* Menu principal */
    S_MENU_TITLE,
    S_MENU_BEGINNER,
    S_MENU_INTERMED,
    S_MENU_ADVANCED,
    S_MENU_SCORES,
    S_MENU_MARKS_ON,
    S_MENU_MARKS_OFF,
    S_LANG_HINT,

    /* Meilleurs temps / nouveau record */
    S_DIFF_BEGINNER,
    S_DIFF_INTERMED,
    S_DIFF_ADVANCED,
    S_SCORES_TITLE,
    S_SCORES_RESET,
    S_SCORES_OK,
    S_SCORES_SAVEERR,
    S_NEWRECORD_TITLE,
    S_NEWRECORD_FMT, /* "%s" (difficulte) puis "%d" (secondes), dans cet ordre */
    S_NEWRECORD_NAME,
    S_DEFAULT_NAME,

    /* Erreurs */
    S_ERR_GRAPH_LINE2,
    S_ERR_GRAPH_LINE3,
    S_ERR_GRAPH_LINE4,
    S_ERR_MOUSE,
    S_ERR_MEMORY,
    S_ERR_SPRITES,
    S_ERR_DOS,
    S_ERR_PRESS_KEY,

    S_COUNT
};

extern int currentLang;

void initLanguage(int argc, char *argv[]); /* code pays DOS, puis /L:xx */
void nextLanguage();                       /* EN -> FR -> DE -> EN ... */
const char *T(int id);                     /* chaine dans la langue courante */

#endif
