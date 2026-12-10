# =============================================================================
#  Makefile principal : compile TOUT le projet (cours, exercices, projets, tests)
# =============================================================================
#
#  make                -> compile tout dans le dossier build/
#  make cours          -> compile uniquement les leçons
#  make exercices      -> compile uniquement les solutions des exercices
#  make projets        -> compile uniquement les jeux / projets
#  make test           -> compile et lance les tests unitaires
#  make run-morpion    -> compile puis lance un projet (remplacer "morpion")
#  make clean          -> supprime le dossier build/
#  make help           -> affiche cette aide
#
#  Options :
#  make RELEASE=1      -> version optimisée (-O2) au lieu de la version debug
#  make SANITIZE=1     -> active AddressSanitizer + UBSan (Linux / macOS seulement)
#  make CC=clang       -> utilise clang au lieu de gcc
# =============================================================================

CC    = gcc
BUILD = build

# --- Extension des exécutables (.exe sous Windows) ---------------------------
ifeq ($(OS),Windows_NT)
    EXE = .exe
else
    EXE =
endif

# --- Options de compilation (les "bonnes pratiques") -------------------------
STD      = -std=c17
WARNINGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wstrict-prototypes \
           -Wold-style-definition -Wundef -Wcast-align -Wnull-dereference

ifdef RELEASE
    OPT = -O2 -DNDEBUG
else
    OPT = -O0 -g3
endif

ifdef SANITIZE
    OPT += -fsanitize=address,undefined -fno-omit-frame-pointer
    LDFLAGS += -fsanitize=address,undefined
endif

CFLAGS  = $(STD) $(WARNINGS) $(OPT)
LDLIBS  = -lm

# =============================================================================
#  1) Les leçons : chaque fichier .c est un programme indépendant
# =============================================================================
# 09-modules contient un programme en plusieurs fichiers -> règle à part
# 10-avance/05_nouveautes_c23.c demande -std=c23 -> règle à part
MODULES_DIR = cours/09-modules
C23_SRC     = cours/10-avance/05_nouveautes_c23.c

COURS_SRC := $(filter-out $(MODULES_DIR)/% $(C23_SRC),$(wildcard cours/*/*.c))
COURS_BIN := $(patsubst %.c,$(BUILD)/%$(EXE),$(COURS_SRC))
MODULES_BIN = $(BUILD)/$(MODULES_DIR)/programme$(EXE)
C23_BIN     = $(BUILD)/cours/10-avance/05_nouveautes_c23$(EXE)

$(BUILD)/cours/%$(EXE): cours/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

$(MODULES_BIN): $(wildcard $(MODULES_DIR)/*.c) $(wildcard $(MODULES_DIR)/*.h)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(wildcard $(MODULES_DIR)/*.c) -o $@ $(LDFLAGS) $(LDLIBS)

# Les nouveautés C23 demandent GCC >= 14 ou Clang >= 18.
$(C23_BIN): $(C23_SRC)
	@mkdir -p $(@D)
	-$(CC) -std=c23 $(WARNINGS) $(OPT) $< -o $@ $(LDFLAGS) \
	    || echo "  (info) ton compilateur ne gere pas encore C23 : lecon ignoree"

# =============================================================================
#  2) Les solutions des exercices
# =============================================================================
EXOS_SRC := $(wildcard exercices/solutions/*.c)
EXOS_BIN := $(patsubst %.c,$(BUILD)/%$(EXE),$(EXOS_SRC))

$(BUILD)/exercices/%$(EXE): exercices/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

# =============================================================================
#  3) Les projets (jeux) : plusieurs fichiers + la bibliothèque "commun"
# =============================================================================
PROJETS = nombre_mystere morpion table_multiplication calculatrice pendu \
          pierre_feuille_ciseaux carnet_contacts

COMMUN_SRC := $(wildcard projets/commun/*.c)
COMMUN_HDR := $(wildcard projets/commun/*.h)

# Modèle de règle, répété pour chaque projet avec $(foreach ...)
define REGLE_PROJET
$(BUILD)/projets/$(1)$(EXE): $(wildcard projets/$(1)/src/*.c) $(wildcard projets/$(1)/src/*.h) $(COMMUN_SRC) $(COMMUN_HDR)
	@mkdir -p $$(@D)
	$$(CC) $$(CFLAGS) -Iprojets/commun $(wildcard projets/$(1)/src/*.c) $(COMMUN_SRC) -o $$@ $$(LDFLAGS) $$(LDLIBS)
endef
$(foreach p,$(PROJETS),$(eval $(call REGLE_PROJET,$(p))))

PROJETS_BIN := $(foreach p,$(PROJETS),$(BUILD)/projets/$(p)$(EXE))

# =============================================================================
#  4) Les tests unitaires (on teste la LOGIQUE, sans le main.c)
# =============================================================================
TESTS = test_calcul test_morpion test_nombre_mystere test_pierre_feuille_ciseaux

$(BUILD)/tests/test_calcul$(EXE): tests/test_calcul.c projets/calculatrice/src/calcul.c
$(BUILD)/tests/test_morpion$(EXE): tests/test_morpion.c projets/morpion/src/morpion.c
$(BUILD)/tests/test_nombre_mystere$(EXE): tests/test_nombre_mystere.c projets/nombre_mystere/src/jeu.c $(COMMUN_SRC)
$(BUILD)/tests/test_pierre_feuille_ciseaux$(EXE): tests/test_pierre_feuille_ciseaux.c projets/pierre_feuille_ciseaux/src/regles.c

TESTS_BIN := $(foreach t,$(TESTS),$(BUILD)/tests/$(t)$(EXE))

# Les tests gardent assert() actif même en RELEASE (pas de -DNDEBUG).
$(TESTS_BIN):
	@mkdir -p $(@D)
	$(CC) $(STD) $(WARNINGS) -O0 -g -Iprojets/commun $(filter %.c,$^) -o $@ $(LDFLAGS) $(LDLIBS)

# =============================================================================
#  Cibles "pratiques"
# =============================================================================
.PHONY: all cours exercices projets test clean help

all: cours exercices projets

cours: $(COURS_BIN) $(MODULES_BIN) $(C23_BIN)
exercices: $(EXOS_BIN)
projets: $(PROJETS_BIN)

test: $(TESTS_BIN)
	@for t in $(TESTS_BIN); do echo "== $$t"; ./$$t || exit 1; done
	@echo "Tous les tests sont passes."

run-%: $(BUILD)/projets/%$(EXE)
	./$<

clean:
	rm -rf $(BUILD)

help:
	@sed -n '2,20p' Makefile
