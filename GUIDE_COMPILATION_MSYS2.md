# Guide de Compilation - GestionStock pour MSYS2

## Prérequis

### 1. Installation de MSYS2

Téléchargez et installez MSYS2 depuis: https://www.msys2.org/

### 2. Installation des Dépendances

Ouvrez le terminal **MSYS2 MinGW 64-bit** et exécutez:

\`\`\`bash
# Mettre à jour le système
pacman -Syu

# Installer les outils de développement
pacman -S base-devel mingw-w64-x86_64-toolchain

# Installer GTK4 et les bibliothèques nécessaires
pacman -S mingw-w64-x86_64-gtk4
pacman -S mingw-w64-x86_64-sqlite3
pacman -S mingw-w64-x86_64-cairo
pacman -S mingw-w64-x86_64-pango
pacman -S mingw-w64-x86_64-pkg-config
\`\`\`

Ou utilisez la commande rapide:

\`\`\`bash
make install-deps
\`\`\`

## Compilation

### Méthode 1: Utiliser le Makefile (Recommandé)

\`\`\`bash
# Compiler l'application
make

# Compiler et exécuter
make run

# Nettoyer les fichiers compilés
make clean
\`\`\`

### Méthode 2: Utiliser le script shell

\`\`\`bash
# Rendre le script exécutable
chmod +x compile_msys2.sh

# Compiler
./compile_msys2.sh
\`\`\`

### Méthode 3: Compilation manuelle

\`\`\`bash
# Créer le dossier build
mkdir -p build

# Compiler les fichiers source
gcc -c src/main.c -o build/main.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/auth.c -o build/auth.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/database.c -o build/database.o `pkg-config --cflags gtk4` -lsqlite3 -Wall -Wextra
gcc -c src/ui_login.c -o build/ui_login.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_main.c -o build/ui_main.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_products.c -o build/ui_products.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/ui_sales.c -o build/ui_sales.o `pkg-config --cflags gtk4` -Wall -Wextra
gcc -c src/pdf_invoice.c -o build/pdf_invoice.o `pkg-config --cflags gtk4` -lcairo -Wall -Wextra
gcc -c src/init_data.c -o build/init_data.o `pkg-config --cflags gtk4` -Wall -Wextra

# Lier l'exécutable
gcc build/*.o -o build/GestionStock.exe \
    `pkg-config --libs gtk4` -lsqlite3 -lcairo -lpango-1.0 -lpangocairo-1.0 -mwindows
\`\`\`

## Exécution

\`\`\`bash
cd build
./GestionStock.exe
\`\`\`

## Structure du Projet

\`\`\`
gestionstock2/
├── src/
│   ├── main.c              # Point d'entrée de l'application
│   ├── auth.c/h            # Système d'authentification
│   ├── database.c/h        # Gestion de la base de données SQLite
│   ├── ui_login.c/h        # Interface de connexion
│   ├── ui_main.c/h         # Fenêtre principale et navigation
│   ├── ui_products.c/h     # Gestion des produits
│   ├── ui_sales.c/h        # Gestion des ventes
│   ├── pdf_invoice.c/h     # Génération de factures PDF
│   ├── init_data.c/h       # Données d'exemple
│   └── style.css           # Styles GTK4
├── build/                  # Dossier de compilation (généré)
├── Makefile.msys2          # Makefile pour MSYS2
├── compile_msys2.sh        # Script de compilation
└── README_GTK.md           # Documentation

\`\`\`

## Identifiants de Connexion

- **Employé**: `azerty`
- **Administrateur**: `querty`

## Fonctionnalités

### Pour tous les utilisateurs:
- Consultation des produits
- Consultation des ventes
- Recherche de produits
- Tableau de bord avec statistiques

### Pour les administrateurs uniquement:
- Ajout/Modification/Suppression de produits
- Enregistrement de nouvelles ventes
- Génération de factures PDF
- Accès aux rapports

## Résolution des Problèmes

### Erreur: "gtk4 not found"

\`\`\`bash
# Vérifier l'installation de GTK4
pkg-config --modversion gtk4

# Réinstaller si nécessaire
pacman -S mingw-w64-x86_64-gtk4
\`\`\`

### Erreur: "sqlite3.h not found"

\`\`\`bash
# Installer SQLite3
pacman -S mingw-w64-x86_64-sqlite3
\`\`\`

### Erreur: "cairo.h not found"

\`\`\`bash
# Installer Cairo
pacman -S mingw-w64-x86_64-cairo
\`\`\`

### L'application ne démarre pas

1. Assurez-vous d'utiliser le terminal **MSYS2 MinGW 64-bit**
2. Vérifiez que le fichier `src/style.css` existe
3. Vérifiez les permissions d'exécution: `chmod +x build/GestionStock.exe`

## Distribution

Pour distribuer l'application, vous devez inclure les DLL GTK4 nécessaires:

\`\`\`bash
# Copier les DLL dans le dossier build
ldd build/GestionStock.exe | grep mingw64 | awk '{print $3}' | xargs -I {} cp {} build/
\`\`\`

Ou utilisez un outil comme `mingw-bundledlls`:

\`\`\`bash
# Installer l'outil
pip install mingw-bundledlls

# Créer un bundle
mingw-bundledlls --copy build/GestionStock.exe
\`\`\`

## Support

Pour toute question ou problème, consultez:
- Documentation GTK4: https://docs.gtk.org/gtk4/
- Documentation MSYS2: https://www.msys2.org/docs/
- SQLite: https://www.sqlite.org/docs.html
