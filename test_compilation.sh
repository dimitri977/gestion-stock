#!/bin/bash
# Script de test de compilation complet
# =====================================

echo "╔════════════════════════════════════════════════════════════╗"
echo "║  Test de Compilation - GestionStock GTK4                   ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

# Couleurs
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m'

# Compteurs
TESTS_PASSED=0
TESTS_FAILED=0

# Fonction de test
test_step() {
    echo -e "${YELLOW}▶ $1${NC}"
}

test_success() {
    echo -e "${GREEN}✓ $1${NC}"
    ((TESTS_PASSED++))
}

test_failure() {
    echo -e "${RED}✗ $1${NC}"
    ((TESTS_FAILED++))
}

# Test 1: Vérifier l'environnement MSYS2
test_step "Test 1: Vérification de l'environnement MSYS2"
if [ "$MSYSTEM" = "MINGW64" ]; then
    test_success "Environnement MINGW64 détecté"
else
    test_failure "Environnement incorrect: $MSYSTEM (attendu: MINGW64)"
fi

# Test 2: Vérifier GCC
test_step "Test 2: Vérification de GCC"
if command -v gcc &> /dev/null; then
    GCC_VERSION=$(gcc --version | head -n1)
    test_success "GCC trouvé: $GCC_VERSION"
else
    test_failure "GCC non trouvé"
fi

# Test 3: Vérifier pkg-config
test_step "Test 3: Vérification de pkg-config"
if command -v pkg-config &> /dev/null; then
    test_success "pkg-config trouvé"
else
    test_failure "pkg-config non trouvé"
fi

# Test 4: Vérifier les dépendances GTK4
test_step "Test 4: Vérification des dépendances"
DEPS=("gtk4" "sqlite3" "cairo" "cairo-pdf")
for dep in "${DEPS[@]}"; do
    if pkg-config --exists "$dep"; then
        VERSION=$(pkg-config --modversion "$dep")
        test_success "$dep trouvé (version $VERSION)"
    else
        test_failure "$dep non trouvé"
    fi
done

# Test 5: Vérifier la structure du projet
test_step "Test 5: Vérification de la structure du projet"
REQUIRED_FILES=(
    "src/main.c"
    "src/database.h"
    "src/database.c"
    "src/auth.h"
    "src/auth.c"
    "src/ui_login.h"
    "src/ui_login.c"
    "src/ui_main.h"
    "src/ui_main.c"
    "src/ui_products.h"
    "src/ui_products.c"
    "src/ui_sales.h"
    "src/ui_sales.c"
    "src/style.css"
    "Makefile"
)

for file in "${REQUIRED_FILES[@]}"; do
    if [ -f "$file" ]; then
        test_success "Fichier trouvé: $file"
    else
        test_failure "Fichier manquant: $file"
    fi
done

# Test 6: Nettoyage avant compilation
test_step "Test 6: Nettoyage des fichiers précédents"
if make clean &> /dev/null; then
    test_success "Nettoyage réussi"
else
    test_failure "Erreur lors du nettoyage"
fi

# Test 7: Compilation
test_step "Test 7: Compilation du projet"
echo ""
if make 2>&1 | tee /tmp/compilation.log; then
    test_success "Compilation réussie"
else
    test_failure "Erreur de compilation (voir /tmp/compilation.log)"
    echo ""
    echo "Dernières lignes du log:"
    tail -20 /tmp/compilation.log
fi

# Test 8: Vérifier l'exécutable
test_step "Test 8: Vérification de l'exécutable"
if [ -f "bin/GestionStock.exe" ]; then
    SIZE=$(du -h bin/GestionStock.exe | cut -f1)
    test_success "Exécutable créé (taille: $SIZE)"
else
    test_failure "Exécutable non trouvé"
fi

# Résumé
echo ""
echo "╔════════════════════════════════════════════════════════════╗"
echo "║  Résumé des Tests                                          ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""
echo -e "${GREEN}Tests réussis: $TESTS_PASSED${NC}"
echo -e "${RED}Tests échoués: $TESTS_FAILED${NC}"
echo ""

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "${GREEN}╔════════════════════════════════════════════════════════════╗${NC}"
    echo -e "${GREEN}║  ✓ TOUS LES TESTS SONT PASSÉS!                            ║${NC}"
    echo -e "${GREEN}║  Le projet est prêt à être utilisé.                       ║${NC}"
    echo -e "${GREEN}╚════════════════════════════════════════════════════════════╝${NC}"
    echo ""
    echo "Lancez l'application avec: make run"
    exit 0
else
    echo -e "${RED}╔════════════════════════════════════════════════════════════╗${NC}"
    echo -e "${RED}║  ✗ CERTAINS TESTS ONT ÉCHOUÉ                              ║${NC}"
    echo -e "${RED}║  Veuillez corriger les erreurs ci-dessus.                 ║${NC}"
    echo -e "${RED}╚════════════════════════════════════════════════════════════╝${NC}"
    exit 1
fi
