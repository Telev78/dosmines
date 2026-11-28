#include <dos.h>
#include <string.h>
#include "lang.h"

/* Textes en ASCII pur : les polices BGI (defaut et vectorielles) ne
   garantissent pas les caracteres accentues. Allemand : ae/oe/ue/ss. */
static const char *const strings[LANG_COUNT][S_COUNT] =
{
    /* ------------------------------ ENGLISH ------------------------------ */
    {
        "MINESWEEPER",
        "1. BEGINNER (9x9)",
        "2. INTERMEDIATE (16x16)",
        "3. EXPERT (30x16)",
        "BEST TIMES (T)",
        "[X] MARKS (?) (M)",
        "[ ] MARKS (?) (M)",
        "[L] English",

        "Beginner",
        "Intermediate",
        "Expert",
        "BEST TIMES",
        "RESET",
        "OK",
        "Save failed!",
        "NEW RECORD!",
        "New record %s: %d s",
        "Enter your name:",
        "Anonymous",

        " ERROR: EGA or VGA graphics card not detected!",
        " This game requires an EGA (640x350) or VGA (640x480) card.",
        " CGA and Hercules cards are not supported.",
        "Error: DOS mouse driver not detected (int 33h)!",
        "ERROR: not enough memory.",
        "ERROR: unable to load the sprites.",
        "ERROR: DOS 3.0 or higher required.",
        "Press any key."
    },
    /* ------------------------------ FRANCAIS ----------------------------- */
    {
        "DEMINEUR",
        "1. DEBUTANT (9x9)",
        "2. INTERMEDIAIRE (16x16)",
        "3. AVANCE (30x16)",
        "MEILLEURS TEMPS (T)",
        "[X] MARQUES (?) (M)",
        "[ ] MARQUES (?) (M)",
        "[L] Francais",

        "Debutant",
        "Intermediaire",
        "Avance",
        "MEILLEURS TEMPS",
        "REINITIALISER",
        "OK",
        "Sauvegarde impossible !",
        "NOUVEAU RECORD !",
        "Nouveau record %s : %d s",
        "Entrez votre nom :",
        "Anonyme",

        " ERREUR : Carte graphique EGA ou VGA non detectee !",
        " Ce jeu necessite une carte EGA (640x350) ou VGA (640x480).",
        " Les cartes CGA et Hercules ne sont pas supportees.",
        "Erreur : Pilote souris DOS non detecte (int 33h) !",
        "ERREUR : memoire insuffisante.",
        "ERREUR : chargement des sprites impossible.",
        "ERREUR : DOS 3.0 ou superieur requis.",
        "Appuyez sur une touche."
    },
    /* ------------------------------ DEUTSCH ------------------------------ */
    {
        "MINENSUCHER",
        "1. ANFAENGER (9x9)",
        "2. MITTEL (16x16)",
        "3. EXPERTE (30x16)",
        "BESTZEITEN (B)",
        "[X] MARKEN (?) (M)",
        "[ ] MARKEN (?) (M)",
        "[L] Deutsch",

        "Anfaenger",
        "Mittel",
        "Experte",
        "BESTZEITEN",
        "ZURUECKSETZEN",
        "OK",
        "Speichern fehlgeschlagen!",
        "NEUER REKORD!",
        "Neuer Rekord %s: %d s",
        "Geben Sie Ihren Namen ein:",
        "Anonym",

        " FEHLER: EGA- oder VGA-Grafikkarte nicht erkannt!",
        " Dieses Spiel benoetigt eine EGA- (640x350) oder VGA-Karte (640x480).",
        " CGA- und Hercules-Karten werden nicht unterstuetzt.",
        "Fehler: DOS-Maustreiber nicht erkannt (int 33h)!",
        "FEHLER: nicht genug Speicher.",
        "FEHLER: Sprites konnten nicht geladen werden.",
        "FEHLER: DOS 3.0 oder hoeher erforderlich.",
        "Beliebige Taste druecken."
    }
};

int currentLang = LANG_EN;

/* Code pays DOS (INT 21h, AH=38h, AL=0). Retourne 0 si indisponible.
   Le code pays n'est renvoye dans BX qu'a partir de DOS 3.0. */
static int getCountryCode()
{
    union REGS r;
    struct SREGS s;
    char buf[34];

    if (_osmajor < 3)
        return 0;

    segread(&s);
    r.x.ax = 0x3800;
    r.x.dx = FP_OFF(buf);
    s.ds = FP_SEG(buf);
    int86x(0x21, &r, &r, &s);
    if (r.x.cflag)
        return 0;
    return r.x.bx;
}

static int langFromCountry(int code)
{
    switch (code)
    {
    case 2:  /* Canada francais */
    case 32: /* Belgique */
    case 33: /* France */
        return LANG_FR;
    case 41: /* Suisse (plurilingue : la touche L permet de changer) */
    case 43: /* Autriche */
    case 49: /* Allemagne */
        return LANG_DE;
    default:
        return LANG_EN;
    }
}

/* Detection automatique, puis /L:xx ou -L:xx (FR, DE, EN) prioritaire */
void initLanguage(int argc, char *argv[])
{
    currentLang = langFromCountry(getCountryCode());

    for (int i = 1; i < argc; i++)
    {
        const char *a = argv[i];
        if ((a[0] == '/' || a[0] == '-') && (a[1] == 'L' || a[1] == 'l') && a[2] == ':')
        {
            const char *code = a + 3;
            if (stricmp(code, "FR") == 0)
                currentLang = LANG_FR;
            else if (stricmp(code, "DE") == 0)
                currentLang = LANG_DE;
            else if (stricmp(code, "EN") == 0)
                currentLang = LANG_EN;
        }
    }
}

void nextLanguage()
{
    currentLang = (currentLang + 1) % LANG_COUNT;
}

const char *T(int id)
{
    if (id < 0 || id >= S_COUNT)
        return "";
    const char *s = strings[currentLang][id];
    if (!s)
        s = strings[LANG_EN][id]; /* chaine manquante : repli anglais */
    return s ? s : "";
}
