# Makefile pour GestionStock GTK4
# Optimisé pour MSYS2 MinGW64 avec GCC
# ==========================================

# Compilateur et outils
CC = gcc
PKG_CONFIG = pkg-config
RM = rm -f
MKDIR = mkdir -p

# Flags de compilation
CFLAGS = -Wall -Wextra -g -O2 -std=c11
CFLAGS += $(shell $(PKG_CONFIG) --cflags gtk4 sqlite3 cairo cairo-pdf)

# Flags de liaison
LDFLAGS = -mwindows
LIBS = $(shell $(PKG_CONFIG) --libs gtk4 sqlite3 cairo cairo-pdf)

# Répertoires
SRCDIR = src
OBJDIR = obj
BINDIR = bin

# Fichiers source
SOURCES = $(SRCDIR)/main.c \
          $(SRCDIR)/database.c \
          $(SRCDIR)/auth.c \
          $(SRCDIR)/ui_login.c \
          $(SRCDIR)/ui_main.c \
          $(SRCDIR)/ui_products.c \
          $(SRCDIR)/ui_sales.c \
          $(SRCDIR)/ui_reports.c \
          $(SRCDIR)/pdf_invoice.c \
          $(SRCDIR)/init_data.c

# Fichiers objets
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

# Exécutable
TARGET = $(BINDIR)/GestionStock.exe

# Couleurs pour les messages (MSYS2 supporte les codes ANSI)
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
NC = \033[0m # No Color

# ==========================================
# Cibles principales
# ==========================================

.PHONY: all clean clean-all run install-deps help check-deps dirs

# Cible par défaut
all: check-deps dirs $(TARGET)
	@echo "$(GREEN)✓ Compilation terminée avec succès!$(NC)"
	@echo "$(YELLOW)Lancez l'application avec: make run$(NC)"

# Créer les répertoires nécessaires
dirs:
	@$(MKDIR) $(OBJDIR) $(BINDIR)

# Vérifier les dépendances
check-deps:
	@echo "Vérification des dépendances..."
	@$(PKG_CONFIG) --exists gtk4 || (echo "$(RED)✗ GTK4 non trouvé!$(NC)" && exit 1)
	@$(PKG_CONFIG) --exists sqlite3 || (echo "$(RED)✗ SQLite3 non trouvé!$(NC)" && exit 1)
	@$(PKG_CONFIG) --exists cairo || (echo "$(RED)✗ Cairo non trouvé!$(NC)" && exit 1)
	@$(PKG_CONFIG) --exists cairo-pdf || (echo "$(RED)✗ Cairo-PDF non trouvé!$(NC)" && exit 1)
	@echo "$(GREEN)✓ Toutes les dépendances sont installées$(NC)"

# Lier l'exécutable
$(TARGET): $(OBJECTS)
	@echo "$(YELLOW)Liaison de $(TARGET)...$(NC)"
	@$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS) $(LIBS)

# Compiler les fichiers source
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo "$(YELLOW)Compilation de $<...$(NC)"
	@$(CC) $(CFLAGS) -c $< -o $@

# ==========================================
# Cibles de nettoyage
# ==========================================

# Nettoyer les fichiers compilés
clean:
	@echo "Nettoyage des fichiers compilés..."
	@$(RM) $(OBJDIR)/*.o $(TARGET)
	@echo "$(GREEN)✓ Nettoyage terminé$(NC)"

# Nettoyer les données (base de données et factures)
clean-data:
	@echo "Suppression de la base de données et des factures..."
	@$(RM) *.db factures/*.pdf
	@echo "$(GREEN)✓ Données supprimées$(NC)"

# Nettoyage complet
clean-all: clean clean-data
	@$(RM) -r $(OBJDIR) $(BINDIR)
	@echo "$(GREEN)✓ Nettoyage complet terminé$(NC)"

# ==========================================
# Cibles utilitaires
# ==========================================

# Lancer l'application
run: $(TARGET)
	@echo "$(GREEN)Lancement de GestionStock...$(NC)"
	@cd $(BINDIR) && ./GestionStock.exe

# Compiler et lancer
build-run: all run

# Installer les dépendances MSYS2
install-deps:
	@echo "$(YELLOW)Installation des dépendances MSYS2...$(NC)"
	@pacman -S --needed --noconfirm \
		mingw-w64-x86_64-gtk4 \
		mingw-w64-x86_64-sqlite3 \
		mingw-w64-x86_64-cairo \
		mingw-w64-x86_64-pkg-config \
		mingw-w64-x86_64-gcc \
		make
	@echo "$(GREEN)✓ Dépendances installées$(NC)"

# Afficher les informations de compilation
info:
	@echo "$(YELLOW)=== Informations de compilation ===$(NC)"
	@echo "Compilateur: $(CC)"
	@echo "Version GCC: $(shell $(CC) --version | head -n1)"
	@echo "PKG_CONFIG: $(PKG_CONFIG)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "LIBS: $(LIBS)"
	@echo "Sources: $(SOURCES)"
	@echo "Objets: $(OBJECTS)"
	@echo "Cible: $(TARGET)"

# Afficher l'aide
help:
	@echo "$(GREEN)=== Makefile pour GestionStock GTK4 ===$(NC)"
	@echo ""
	@echo "$(YELLOW)Commandes disponibles:$(NC)"
	@echo "  make              - Compiler l'application"
	@echo "  make run          - Lancer l'application"
	@echo "  make build-run    - Compiler et lancer"
	@echo "  make clean        - Supprimer les fichiers compilés"
	@echo "  make clean-data   - Supprimer la base de données et factures"
	@echo "  make clean-all    - Nettoyage complet"
	@echo "  make install-deps - Installer les dépendances MSYS2"
	@echo "  make info         - Afficher les informations de compilation"
	@echo "  make help         - Afficher cette aide"
	@echo ""
	@echo "$(YELLOW)Prérequis:$(NC)"
	@echo "  - MSYS2 MinGW 64-bit"
	@echo "  - GCC"
	@echo "  - GTK4, SQLite3, Cairo"
	@echo ""
	@echo "$(YELLOW)Installation des dépendances:$(NC)"
	@echo "  make install-deps"
