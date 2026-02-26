#!/bin/bash

# Script de compilation finale avec vérification complète
# Pour MSYS2 MinGW 64-bit

set -e  # Arrêter en cas d'erreur

echo "========================================="
echo "  COMPILATION FINALE - GESTIONSTOCK"
echo "========================================="
echo ""

# Couleurs
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Vérifier l'environnement MSYS2
echo -e "${YELLOW}[1/6] Vérification de l'environnement...${NC}"
if [[ "$MSYSTEM" != "MINGW64" ]]; then
    echo -e "${RED}❌ Erreur: Vous devez utiliser MSYS2 MinGW 64-bit${NC}"
    echo "   Lancez 'MSYS2 MinGW 64-bit' depuis le menu Démarrer"
    exit 1
fi
echo -e "${GREEN}✅ Environnement MSYS2 MinGW 64-bit détecté${NC}"
echo ""

# Vérifier GCC
echo -e "${YELLOW}[2/6] Vérification du compilateur GCC...${NC}"
if ! command -v gcc &> /dev/null; then
    echo -e "${RED}❌ GCC non trouvé${NC}"
    exit 1
fi
GCC_VERSION=$(gcc --version | head -n1)
echo -e "${GREEN}✅ $GCC_VERSION${NC}"
echo ""

# Vérifier les dépendances
echo -e "${YELLOW}[3/6] Vérification des dépendances...${NC}"
MISSING_DEPS=0

check_dep() {
    if pkg-config --exists "$1" 2>/dev/null; then
        VERSION=$(pkg-config --modversion "$1")
        echo -e "${GREEN}✅ $1 ($VERSION)${NC}"
    else
        echo -e "${RED}❌ $1 manquant${NC}"
        MISSING_DEPS=1
    fi
}

check_dep "gtk4"
check_dep "sqlite3"
check_dep "cairo"
check_dep "pangocairo"

if [ $MISSING_DEPS -eq 1 ]; then
    echo ""
    echo -e "${YELLOW}Installation des dépendances manquantes...${NC}"
    pacman -S --noconfirm mingw-w64-x86_64-gtk4 mingw-w64-x86_64-sqlite3 \
              mingw-w64-x86_64-cairo mingw-w64-x86_64-pango
fi
echo ""

# Nettoyage
echo -e "${YELLOW}[4/6] Nettoyage des fichiers de compilation précédents...${NC}"
make clean 2>/dev/null || true
echo -e "${GREEN}✅ Nettoyage terminé${NC}"
echo ""

# Compilation
echo -e "${YELLOW}[5/6] Compilation du projet...${NC}"
echo "----------------------------------------"
if make; then
    echo "----------------------------------------"
    echo -e "${GREEN}✅ Compilation réussie!${NC}"
else
    echo "----------------------------------------"
    echo -e "${RED}❌ Erreur de compilation${NC}"
    exit 1
fi
echo ""

# Vérification de l'exécutable
echo -e "${YELLOW}[6/6] Vérification de l'exécutable...${NC}"
if [ -f "gestionstock.exe" ]; then
    SIZE=$(du -h gestionstock.exe | cut -f1)
    echo -e "${GREEN}✅ gestionstock.exe créé ($SIZE)${NC}"
else
    echo -e "${RED}❌ Exécutable non trouvé${NC}"
    exit 1
fi
echo ""

# Résumé
echo "========================================="
echo -e "${GREEN}  ✅ COMPILATION TERMINÉE AVEC SUCCÈS${NC}"
echo "========================================="
echo ""
echo "Pour lancer l'application:"
echo "  ./gestionstock.exe"
echo ""
echo "Ou utilisez:"
echo "  make run"
echo ""
echo "Comptes de test:"
echo "  Admin    - admin / admin123"
echo "  Employé  - employe / employe123"
echo ""
