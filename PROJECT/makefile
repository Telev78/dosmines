# Chemins du projet
SRC_DIR   = ..\SRC
BUILD_DIR = ..\BUILD
OBJ_DIR   = ..\OBJ
EXE 	  = DOSMINES.EXE

# Chemins Borland C++ 3.1
BC_PATH  = C:\BORLANDC
INCLUDES = -I$(BC_PATH)\INCLUDE -I$(SRC_DIR)
LIBS     = -L$(BC_PATH)\LIB
BGI      = $(BC_PATH)\BGI
CC       = bcc

# Indique à Borland Make où chercher les fichiers sources .cpp
.path.cpp = $(SRC_DIR)
.autodepend

# Par défaut, si DEBUG n'est pas défini, on est en Release
!ifdef DEBUG
CFLAGS = -ml -v -y -O- -N $(INCLUDES)    # Model Large, Debug info, Pas d'optimisation
!else
CFLAGS = -ml -v- -O2 -vi -1- -y- $(INCLUDES) # Model Large, Pas de debug info, Optimisation vitesse
!endif

TARGET = $(BUILD_DIR)\$(EXE)

# Fichiers objets générés dans le dossier build
BUILD_OBJS = $(OBJ_DIR)\main.obj \
             $(OBJ_DIR)\minesapp.obj \
             $(OBJ_DIR)\board.obj \
             $(OBJ_DIR)\video.obj \
             $(OBJ_DIR)\mouse.obj \
             $(OBJ_DIR)\assetdef.obj \
			 $(OBJ_DIR)\lang.obj \
			 $(OBJ_DIR)\scores.obj \
             $(OBJ_DIR)\egavga.obj \
             $(OBJ_DIR)\sans.obj \
             $(OBJ_DIR)\litt.obj

# 1. RÈGLE DE LIAISON FINALE
$(TARGET): $(BUILD_OBJS)
	$(CC) $(CFLAGS) $(LIBS) -e$(TARGET) @&&|
$(BUILD_OBJS) graphics.lib
|

$(OBJ_DIR)\egavga.obj: $(BGI)\EGAVGA.BGI
	$(BGI)\bgiobj $(BGI)\EGAVGA.BGI $(OBJ_DIR)\egavga.obj _EGAVGA_driver

$(OBJ_DIR)\sans.obj: $(BGI)\SANS.CHR
	$(BGI)\bgiobj $(BGI)\SANS.CHR $(OBJ_DIR)\sans.obj _sansserif_font

$(OBJ_DIR)\litt.obj: $(BGI)\LITT.CHR
	$(BGI)\bgiobj $(BGI)\LITT.CHR $(OBJ_DIR)\litt.obj _small_font

# 2. RÈGLE GÉNÉRIQUE DE COMPILATION (.cpp -> .obj dans OBJ_DIR)
.cpp.obj:
	$(CC) $(CFLAGS) -n$(OBJ_DIR) -c $<

# Nettoyage complet
clean:
	del $(OBJ_DIR)\*.OBJ
	del $(TARGET)
	del $(BUILD_DIR)\log.txt