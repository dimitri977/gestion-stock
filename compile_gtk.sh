#!/bin/bash

echo "========================================"
echo "  Compilation de GestionStock GTK4"
echo "========================================"
echo ""

# Check if pkg-config is available
if ! command -v pkg-config &> /dev/null; then
    echo "ERREUR: pkg-config non trouvé!"
    echo "Veuillez installer les outils de développement"
    exit 1
fi

echo "[1/3] Vérification des dépendances..."
if ! pkg-config --exists gtk4 sqlite3 cairo cairo-pdf; then
    echo "ERREUR: Dépendances manquantes!"
    echo "Installez-les avec:"
    echo "  pacman -S mingw-w64-x86_64-gtk4 mingw-w64-x86_64-sqlite3 mingw-w64-x86_64-cairo"
    exit 1
fi
echo "   OK - Toutes les dépendances sont installées"

echo ""
echo "[2/3] Compilation en cours..."
if ! make -f Makefile.gtk; then
    echo ""
    echo "ERREUR: La compilation a échoué!"
    exit 1
fi

echo ""
echo "[3/3] Compilation terminée avec succès!"
echo ""
echo "========================================"
echo "  Pour lancer l'application:"
echo "  ./GestionStockGTK.exe"
echo "========================================"
