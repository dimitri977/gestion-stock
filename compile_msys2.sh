#!/bin/bash
# Script de compilation pour MSYS2/MinGW64
# Assurez-vous d'avoir installé les dépendances avec:
# pacman -S mingw-w64-x86_64-gtk4 mingw-w64-x86_64-sqlite3 mingw-w64-x86_64-cairo mingw-w64-x86_64-pango

echo "=== Compilation de GestionStock pour MSYS2 ==="

# Créer le dossier de sortie
mkdir -p build

# Compiler tous les fichiers source
echo "Compilation des fichiers source..."

gcc -c src/main.c -o build/main.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/auth.c -o build/auth.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/database.c -o build/database.o `pkg-config --cflags gtk4` -lsqlite3 -Wall -Wextra
gcc -c src/ui_login.c -o build/ui_login.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_main.c -o build/ui_main.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_products.c -o build/ui_products.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_sales.c -o build/ui_sales.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/pdf_invoice.c -o build/pdf_invoice.o `pkg-config --cflags gtk4` -lcairo -Wall -Wextra
gcc -c src/init_data.c -o build/init_data.o `pkg-config --cflags gtk4` -Wall -Wextra

# Lier tous les fichiers objets
echo "Liaison des fichiers objets..."

gcc build/main.o build/auth.o build/database.o build/ui_login.o build/ui_main.o \
    build/ui_products.o build/ui_sales.o build/pdf_invoice.o build/init_data.o \
    -o build/GestionStock.exe \
    `pkg-config --libs gtk4` -lsqlite3 -lcairo -lpango-1.0 -lpangocairo-1.0 \
    -mwindows

if [ $? -eq 0 ]; then
    echo "=== Compilation réussie! ==="
    echo "L'exécutable se trouve dans: build/GestionStock.exe"
    echo ""
    echo "Pour exécuter l'application:"
    echo "  cd build && ./GestionStock.exe"
else
    echo "=== Erreur de compilation ==="
    exit 1
fi
