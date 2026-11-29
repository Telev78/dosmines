# Démineur DOS Edition

Clone rétro du **Démineur** (*Minesweeper*) pour **MS-DOS**, écrit en C++ pour **Borland C++ 3.1**.

Le jeu détecte automatiquement une carte **EGA** ou **VGA** au démarrage. L'exécutable est **autonome** : le pilote graphique BGI, les polices vectorielles et la sprite sheet par défaut sont incorporés dans le binaire, aucun fichier annexe n'est nécessaire pour jouer.

---

## Fonctionnalités

* **Trois niveaux classiques :** Débutant (9x9, 10 mines), Intermédiaire (16x16, 40 mines), Avancé (30x16, 99 mines).
* **Affichage EGA (640x350) et VGA (640x480)**, 16 couleurs, avec correction du rapport d'aspect en EGA.
* **Commandes complètes :** drapeaux, points d'interrogation (optionnels), chord (double clic), et annulation d'un clic en faisant glisser la souris hors de la case.
* **Premier clic toujours sûr**, révélation automatique des zones vides.
* **Chronomètre** jusqu'à 999 secondes, compteur de mines restantes, bouton émoji qui réagit aux actions.
* **Meilleurs temps** sauvegardés pour chaque niveau.
* **Trois langues :** français, anglais et allemand, choisies automatiquement d'après le code pays de MS-DOS, ou forcées en ligne de commande (`/L:FR`, `/L:EN`, `/L:DE`). Changement possible à tout moment avec la touche `L` dans le menu.
* **Thèmes personnalisables :** un fichier `asset.bmp` présent dans le répertoire de lancement remplace les sprites intégrés.

---

## Aperçu

<p align="center">
  <img src="DOCS/screenshots/menu_principal.png" width="45%" alt="Menu principal - sélection de la difficulté" />
  <img src="DOCS/screenshots/meilleurs_temps.png" width="45%" alt="Tableau des meilleurs temps" />
</p>

---

## Configuration requise

* **MS-DOS 3.0 ou supérieur**, ou compatible (FreeDOS, DOSBox, DOSBox Staging, DOSBox-X, 86Box...).
* **Processeur 8086/8088 ou supérieur** (testé sur un XT à 4,77 MHz).
* **Carte EGA ou VGA** disposant de 128ko de mémoire vidéo pour le mode 640x350 en 16 couleurs. Les cartes CGA, Hercules et MCGA ne sont pas supportées.
* **Un pilote de souris DOS** compatible INT 33h. Sans lui, le jeu affiche un message d'erreur et s'arrête.

Sous émulateur, réglez au minimum `machine=ega`, ou idéalement `machine=svga_s3` (VGA) pour DOSBox.

---

## Jouer

### Commandes en partie

| Action | Commande |
|---|---|
| Révéler une case | Clic gauche (validé au relâchement) |
| Marquer une case | Clic droit : drapeau, puis `?` si l'option est active, puis case vide |
| Chord (révéler les voisines) | Clic gauche + clic droit sur un chiffre dont le nombre de drapeaux voisins est égal au chiffre |
| Annuler un clic | Faire glisser la souris hors de la case avant de relâcher |
| Recommencer | Clic sur l'émoji (en cours de partie ou après la fin) |
| Retour au menu | `Échap` en partie, ou n'importe quelle touche après la fin |

Le compteur de gauche affiche les mines restantes (il peut descendre en négatif si vous posez trop de drapeaux). Le chronomètre démarre au premier clic.

### Menu principal

| Touche | Action |
|---|---|
| `1`, `2`, `3` | Lancer Débutant, Intermédiaire ou Avancé |
| `T` (ou `S`, ou `B` en allemand) | Afficher les meilleurs temps |
| `M` (ou `?`) | Activer ou désactiver les points d'interrogation |
| `L` | Changer de langue (EN, FR, DE) |
| `Échap` | Quitter |

Tout est aussi accessible à la souris.

### Langue

Au démarrage, la langue est choisie d'après le **code pays configuré dans MS-DOS** (`COUNTRY=` dans `CONFIG.SYS`, ou réglage de l'émulateur) :

| Code pays | Langue |
|---|---|
| 2 (Canada français), 32 (Belgique), 33 (France) | Français |
| 41 (Suisse), 43 (Autriche), 49 (Allemagne) | Allemand |
| tout autre code, ou DOS sans code pays | Anglais |

Le paramètre `/L:xx` (ou `-L:xx`) impose une langue et l'emporte sur la détection :

```cmd
DOSMINES /L:DE
DOSMINES /L:FR
DOSMINES /L:EN
```

Dans le menu principal, la touche `L` passe à la langue suivante (anglais, français, allemand) et la langue courante est rappelée en bas de l'écran. Ce choix n'est pas mémorisé : au prochain lancement, la détection automatique s'applique de nouveau.

Les textes sont en ASCII : l'allemand s'écrit sans accents ni ß (`ae`, `oe`, `ue`, `ss`), car les polices graphiques BGI ne garantissent pas les caractères accentués. Les messages d'erreur affichés avant le passage en mode graphique sont eux aussi traduits.

### Meilleurs temps

Un seul record est conservé par niveau. Quand vous battez un record, le jeu vous demande votre nom (15 caractères maximum, `Entrée` pour valider ; sans nom, le record est enregistré sous « Anonyme », « Anonymous » ou « Anonym » selon la langue). Un nom déjà enregistré dans `SCORES.DAT` n'est pas traduit si vous changez de langue ensuite ; les niveaux jamais battus affichent le nom par défaut dans la langue courante.

Les scores sont enregistrés dans **`SCORES.DAT`, dans le même dossier que l'exécutable**. Si ce fichier ne peut pas être écrit (lecture seule, support protégé), l'écran des meilleurs temps affiche « Sauvegarde impossible ! » et les records ne sont conservés que pour la session en cours. Dans l'écran des scores, `R` réinitialise les temps, `Échap`, `Entrée` ou `O` ferment la fenêtre.

---

## Compilation

### Prérequis

* **DOSBox**, ou une variante (DOSBox-X, DOSBox Staging...).
* Le dossier d'installation de **Borland C++ 3.1** (`BORLANDC`), avec ses sous-dossiers :
  ```text
  BORLANDC/
  ├── BIN/
  ├── INCLUDE/
  ├── LIB/
  └── BGI/
  ```

Ce dossier peut être placé **n'importe où** sur votre machine, de préférence seul dans un dossier dédié. Le réglage utilisateur `borland.path` désigne le dossier **qui contient** `BORLANDC`, et non `BORLANDC` lui-même (voir ci-dessous).

Pour la compilation, deux lecteurs sont montés dans DOSBox :

| Lecteur | Contenu |
|---|---|
| `C:` | le dossier qui contient `BORLANDC` |
| `D:` | le dossier racine du projet |

Les tâches VS Code font ce montage automatiquement, et le compilateur se trouve ainsi dans `C:\BORLANDC`, son emplacement habituel sur un PC sous DOS, attendu par le makefile (`BC_PATH = C:\BORLANDC`).

### Avec Visual Studio Code

Les chemins propres à votre machine (DOSBox et Borland) se définissent dans vos réglages **utilisateur** : `Ctrl+Shift+P`, puis `Preferences: Open User Settings (JSON)`. Ajoutez les lignes qui correspondent à votre système.

Dans ces exemples, `BORLANDC` se trouve dans le dossier `Outils` (ou `outils`).

Sous Windows :

```json
"dosbox.windows.installPath": "C:\\Chemin\\Vers\\DOSBox",
"dosbox.windows.executableName": "dosbox.exe",
"borland.path": "C:\\Chemin\\Vers\\Outils"
```

Sous Linux (chemin absolu, sans `~`) :

```json
"dosbox.linux.binaryName": "dosbox",
"borland.path": "/home/<nom>/dev/outils"
```

Pour une autre variante de DOSBox, adaptez le nom de l'exécutable (par exemple `dosbox-x.exe`).

Ne recopiez pas ces réglages dans `.vscode/settings.json` : un réglage du projet est prioritaire sur celui de l'utilisateur. Le fichier du projet désigne seulement la configuration de DOSBox à utiliser, `DOSBOX.CONF`, à la racine. Pour essayer l'affichage EGA, vous pouvez y activer la ligne `machine=ega` à la place de `machine=svga_s3`.

Tâches disponibles (`Ctrl+Shift+P`, puis `Tasks: Run Task` ou `Tâches : exécuter la tâche`) :

| Tâche | Effet |
|---|---|
| Compiler sous Borland C++ 3.1 - DEBUG (DOSBox) | Version de débogage (tâche de build par défaut, `Ctrl+Shift+B`) |
| Compiler sous Borland C++ 3.1 - RELEASE (DOSBox) | Version optimisée |
| Exécuter l'application DOS | Lance le jeu |
| Nettoyer le projet DOS (Clean) | Supprime les fichiers produits |
| Ouvre DOS | Ouvre DOSBox dans le dossier `BUILD` |

Avant une compilation, la tâche de préparation vérifie que `borland.path` contient bien le compilateur et crée les dossiers `BUILD` et `OBJ`. L'exécutable est produit dans `BUILD\DOSMINES.EXE` et le journal de compilation dans `BUILD\LOG.TXT`.

### Avec l'IDE Borland C++

Un fichier de projet est disponible dans `PROJECT/` :

1. Montez le projet en `D:` et le compilateur en `C:`, puis lancez `BC.EXE` et ouvrez `DOSMINES.PRJ` (dossier `PROJECT`).
2. **Important :** le projet utilise `OBJ\EGAVGA.OBJ`, `OBJ\SANS.OBJ` et `OBJ\LITT.OBJ` (pilote graphique et polices). Si vous n'avez jamais lancé `make`, générez-les d'abord avec `BGIOBJ.EXE`, depuis le dossier `PROJECT` :
   ```cmd
   mkdir ..\OBJ
   D:\BGI\bgiobj D:\BGI\EGAVGA.BGI ..\OBJ\egavga.obj _EGAVGA_driver
   D:\BGI\bgiobj D:\BGI\SANS.CHR ..\OBJ\sans.obj _sansserif_font
   D:\BGI\bgiobj D:\BGI\LITT.CHR ..\OBJ\litt.obj _small_font
   ```
   Sans cette étape, l'édition de liens échouera.
3. Lancez la compilation (*Compile > Build all*).

### Avec le makefile

Depuis `PROJECT\`, la commande `make` produit la version Release (modèle large, optimisation vitesse, code 8086). La commande `make -DDEBUG` produit une version de débogage avec contrôle du dépassement de pile (`-N`). `make clean` supprime les objets, l'exécutable et le journal. Tout nouveau fichier source doit être ajouté à `BUILD_OBJS` dans le makefile. Les dépendances sur les fichiers d'en-tête sont gérées automatiquement.

---

## Personnaliser les sprites (`asset.bmp`)

Si un fichier `asset.bmp` est présent dans le répertoire courant au lancement du jeu (en pratique, à côté de `DOSMINES.EXE` si vous le lancez depuis son dossier), il est utilisé à la place de la sprite sheet intégrée. S'il est absent ou invalide, le jeu bascule sur la version intégrée.

### Format attendu

* BMP **4 bits** (16 couleurs maximum), **non compressé**, orientation standard (lignes de bas en haut).
* Taille d'au moins **169 x 84 pixels**.
* Les sprites sont séparés par 1 pixel et placés à ces positions (coin haut-gauche de chaque sprite) :

| Ligne (Y) | Contenu | Taille | Pas horizontal |
|---|---|---|---|
| 1 | 12 chiffres de compteur : 1 à 9, 0, tiret, vide | 13x23 | 14 px (départ X=1) |
| 25 | 5 émojis : normal, enfoncé, surpris, victoire, défaite | 24x24 | 25 px (départ X=1) |
| 50 | 8 cases : non révélée, vide, drapeau, `?`, `?` enfoncé, mine, mine explosée, fausse mine | 16x16 | 17 px (départ X=1) |
| 67 | 8 chiffres de proximité : 1 à 8 | 16x16 | 17 px (départ X=1) |

### Couleurs de l'interface

* Les biseaux et le fond des panneaux sont lus **directement dans le sprite de la case non révélée** : pixel (1, 50) pour la lumière, pixel (16, 65) pour l'ombre, pixel (8, 58) pour la surface.
* Le fond des compteurs est la couleur la plus sombre de la palette.
* Le pointeur de souris DOS utilise l'index `15` : placez-y le **blanc**, et la couleur la plus sombre à l'index `0`. L'outil `TOOLS/remap_palette.py` s'en charge sans modifier l'image.

### Régénérer la sprite sheet intégrée

Pour changer l'asset embarqué dans l'exécutable, remplacez le BMP source, lancez `TOOLS/bin2c.py` (il régénère `SRC/assetdef.cpp` et `SRC/assetdef.h`), puis recompilez.

---

## Outils (`TOOLS/`)

Trois scripts Python aident à gérer les ressources graphiques :

* **`bin2c.py`** : convertit `asset.bmp` en tableau d'octets C++ qualifié `far` (`SRC/assetdef.cpp` et `SRC/assetdef.h`) pour l'intégrer à l'exécutable.
* **`palette.py`** : inspecte un BMP indexé 4 ou 8 bits et en exporte la palette sous forme d'image PNG (pavés de couleurs avec index et code hexadécimal).
* **`remap_palette.py`** : réordonne la palette d'un BMP indexé sans toucher aux pixels, pour placer la couleur la plus sombre à l'index `0` et le blanc pur à l'index `15`.

---

## Notes techniques

### Rendu EGA et correction d'aspect

En EGA (640x350), les pixels ne sont pas carrés : sur un moniteur 4:3, ils sont étirés verticalement. Pour que les sprites gardent des proportions carrées, le moteur réduit leur hauteur au chargement, en RAM, par échantillonnage au plus proche voisin :

* cases et chiffres de proximité : 16 → 12 lignes ;
* émojis : 24 → 18 lignes ;
* chiffres de compteur : 23 → 17 lignes.

Le facteur théorique est 350/480, soit environ 73 %, arrondi à 75 % (74 % pour les chiffres de compteur). Cette réduction ne coûte rien pendant la partie, mais certains traits horizontaux d'un pixel peuvent disparaître. L'interface (menus, boutons, polices, boîtes de dialogue) est recalculée et recentrée selon la hauteur détectée.

### Palette

* **VGA :** les couleurs 24 bits du BMP sont écrites directement dans les registres du DAC. L'affichage est coupé pendant le chargement pour éviter tout scintillement.
* **EGA :** chaque canal est ramené à 2 bits (64 couleurs possibles) et la palette est reprogrammée par `setpalette`.

### Moteur de jeu

* Placement des mines au premier clic, qui garantit une case sûre.
* Cascade de révélation **itérative** (aucune récursion), avec pile explicite.
* Liste des cases modifiées (*dirty list*) : seules les cases changées sont redessinées.
* Actions validées au **relâchement** du bouton. Pendant l'appui, la case visée et ses voisines (chord) s'enfoncent visuellement et se relèvent si la souris sort.
* Détection des cases adaptée à la hauteur des cellules (16 px en VGA, 12 px en EGA).
* Les boucles d'attente rendent la main au système (INT 2Fh, `AX=1680h`, puis `HLT`) pour ne pas occuper le processeur de l'hôte.
* La pile est portée à 16 Ko, et le chargement du BMP est validé (format, dimensions, taille) avant tout accès.

---

## Comparaison VGA et EGA

Les captures ci-dessous restituent l'affichage sur un moniteur 4:3.

#### Victoire

> Les cases conservent un aspect carré dans les deux modes. L'en-tête s'ajuste à la hauteur des sprites (16 px en VGA, 12 px en EGA).

<p align="center">
  <img src="DOCS/screenshots/partie_gagne.png" width="48%" alt="Partie gagnée - VGA (640x480)" />
  <img src="DOCS/screenshots/partie_gagne_ega.png" width="48%" alt="Partie gagnée - EGA (640x350 corrigé)" />
</p>

#### Nouveau record

> Les boîtes de dialogue s'adaptent en hauteur pour compenser la déformation du mode EGA.

<p align="center">
  <img src="DOCS/screenshots/nouveau_record.png" width="48%" alt="Saisie du nom - VGA" />
  <img src="DOCS/screenshots/nouveau_record_ega.png" width="48%" alt="Saisie du nom - EGA" />
</p>

#### Défaite (VGA)

> Révélation des mines et des faux drapeaux, émoji de défaite.

<p align="center">
  <img src="DOCS/screenshots/partie_perdu.png" width="60%" alt="Partie perdue - VGA" />
</p>

---

## Crédits et licence

* **Développement :** Telev, avec l'aide d'un agent IA.
* **Sprites :** un grand merci à **Black Squirrel** pour la sprite sheet originale du Démineur.
* **Licence :** le code source est publié sous [The Unlicense](LICENSE) (domaine public) : utilisez-le comme vous voulez. Les sprites restent la création de Black Squirrel et ne sont pas couverts par cette licence.