# Guide de Compilation - GestionStock GTK4
## Pour MSYS2 MinGW64 avec GCC

---

## Prérequis

### 1. Installation de MSYS2

1. Téléchargez MSYS2 depuis: https://www.msys2.org/
2. Installez MSYS2 (par défaut dans `C:\msys64`)
3. Lancez **MSYS2 MinGW 64-bit** depuis le menu Démarrer

### 2. Mise à jour du système

\`\`\`bash
pacman -Syu
\`\`\`

Si MSYS2 se ferme, relancez-le et exécutez à nouveau:

\`\`\`bash
pacman -Syu
\`\`\`

---

## Installation des dépendances

### Méthode automatique (recommandée)

\`\`\`bash
make install-deps
\`\`\`

### Méthode manuelle

\`\`\`bash
pacman -S --needed \
    mingw-w64-x86_64-gtk4 \
    mingw-w64-x86_64-sqlite3 \
    mingw-w64-x86_64-cairo \
    mingw-w64-x86_64-pkg-config \
    mingw-w64-x86_64-gcc \
    make
\`\`\`

---

## Compilation

### Méthode 1: Script automatique (recommandée)

\`\`\`bash
./build.sh
\`\`\`

Le script va:
- Vérifier l'environnement MSYS2
- Vérifier et installer les dépendances manquantes
- Nettoyer les anciens fichiers
- Compiler l'application
- Afficher les instructions de lancement

### Méthode 2: Makefile

\`\`\`bash
# Compilation simple
make

# Compilation et lancement
make run

# Compilation avec nettoyage préalable
make clean && make
\`\`\`

### Méthode 3: Compilation manuelle

\`\`\`bash
# Créer les répertoires
mkdir -p obj bin

# Compiler les fichiers source
gcc -Wall -Wextra -g -O2 -std=c11 \
    $(pkg-config --cflags gtk4 sqlite3 cairo cairo-pdf) \
    -c src/main.c -o obj/main.o

gcc -Wall -Wextra -g -O2 -std=c11 \
    $(pkg-config --cflags gtk4 sqlite3 cairo cairo-pdf) \
    -c src/database.c -o obj/database.o

# ... (répéter pour tous les fichiers .c)

# Lier l'exécutable
gcc obj/*.o -o bin/GestionStock.exe \
    -mwindows \
    $(pkg-config --libs gtk4 sqlite3 cairo cairo-pdf)
\`\`\`

---

## Lancement de l'application

\`\`\`bash
# Depuis le répertoire racine
./bin/GestionStock.exe

# Ou avec make
make run
\`\`\`

---

## Commandes Makefile disponibles

| Commande | Description |
|----------|-------------|
| `make` | Compiler l'application |
| `make run` | Lancer l'application |
| `make build-run` | Compiler et lancer |
| `make clean` | Supprimer les fichiers compilés |
| `make clean-data` | Supprimer la base de données et factures |
| `make clean-all` | Nettoyage complet |
| `make install-deps` | Installer les dépendances MSYS2 |
| `make info` | Afficher les informations de compilation |
| `make help` | Afficher l'aide |

---

## Résolution des problèmes

### Erreur: "gtk4 not found"

\`\`\`bash
pacman -S mingw-w64-x86_64-gtk4
\`\`\`

### Erreur: "sqlite3 not found"

\`\`\`bash
pacman -S mingw-w64-x86_64-sqlite3
\`\`\`

### Erreur: "cairo not found"

\`\`\`bash
pacman -S mingw-w64-x86_64-cairo
\`\`\`

### Erreur: "pkg-config not found"

\`\`\`bash
pacman -S mingw-w64-x86_64-pkg-config
\`\`\`

### Erreur: "gcc not found"

\`\`\`bash
pacman -S mingw-w64-x86_64-gcc make
\`\`\`

### L'application ne se lance pas

1. Vérifiez que vous êtes dans **MSYS2 MinGW 64-bit** (pas MSYS2 MSYS)
2. Vérifiez que toutes les DLL sont accessibles:
   \`\`\`bash
   ldd bin/GestionStock.exe
   \`\`\`
3. Assurez-vous que le répertoire MinGW64 est dans le PATH

### Erreurs de compilation

1. Nettoyez et recompilez:
   \`\`\`bash
   make clean-all && make
   \`\`\`

2. Vérifiez les versions des dépendances:
   \`\`\`bash
   make info
   \`\`\`

3. Vérifiez les logs de compilation pour identifier le fichier problématique

---

## Structure du projet

\`\`\`
GestionStock/
├── src/                    # Code source
│   ├── main.c             # Point d'entrée
│   ├── database.c/h       # Gestion base de données
│   ├── auth.c/h           # Authentification
│   ├── ui_login.c/h       # Interface de connexion
│   ├── ui_main.c/h        # Interface principale
│   ├── ui_products.c/h    # Gestion des produits
│   ├── ui_sales.c/h       # Gestion des ventes
│   ├── pdf_invoice.c/h    # Génération de factures PDF
│   ├── init_data.c/h      # Données de test
│   └── style.css          # Styles GTK
├── obj/                    # Fichiers objets (généré)
├── bin/                    # Exécutable (généré)
├── factures/              # Factures PDF (généré)
├── Makefile               # Fichier de compilation
├── build.sh               # Script de compilation
└── COMPILATION_MSYS2.md   # Ce fichier
\`\`\`

---

## Informations de compilation

- **Compilateur**: GCC (MinGW64)
- **Standard C**: C11
- **Flags de compilation**: `-Wall -Wextra -g -O2 -std=c11`
- **Bibliothèques**: GTK4, SQLite3, Cairo, Cairo-PDF
- **Système de build**: GNU Make

---

## Identifiants par défaut

Après la première compilation, l'application créera automatiquement:

**Administrateur:**
- Nom d'utilisateur: `admin`
- Mot de passe: `admin123`

**Employé:**
- Nom d'utilisateur: `employe`
- Mot de passe: `employe123`

---

## Support

Pour toute question ou problème:
1. Vérifiez que vous utilisez **MSYS2 MinGW 64-bit**
2. Assurez-vous que toutes les dépendances sont installées
3. Consultez les logs de compilation pour identifier les erreurs
4. Utilisez `make info` pour vérifier la configuration

---

**Bonne compilation! 🚀**
