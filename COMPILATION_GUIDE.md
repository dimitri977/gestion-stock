# Guide de Compilation - GestionStock GTK4

## ✅ Erreurs Corrigées

Les erreurs suivantes ont été résolues :
- ❌ `database.h:55` - Balise `</merged_code` supprimée
- ❌ `auth.h:34` - Balise `</merged_code` supprimée  
- ✅ Tous les typedef sont maintenant corrects
- ✅ Toutes les déclarations de fonctions sont présentes

## 🚀 Compilation

### Méthode 1 : Compilation Automatique
\`\`\`bash
./build.sh
\`\`\`

### Méthode 2 : Make
\`\`\`bash
make clean
make
./gestionstock.exe
\`\`\`

### Méthode 3 : GCC Direct
\`\`\`bash
gcc -o gestionstock.exe \
    src/main.c \
    src/database.c \
    src/auth.c \
    src/ui_login.c \
    src/ui_main.c \
    src/ui_products.c \
    src/ui_sales.c \
    src/pdf_invoice.c \
    src/init_data.c \
    $(pkg-config --cflags --libs gtk4 sqlite3 cairo pango) \
    -Wall -Wextra -O2
\`\`\`

## 📋 Prérequis MSYS2

Assurez-vous d'avoir installé les dépendances :
\`\`\`bash
pacman -S mingw-w64-x86_64-gtk4 \
          mingw-w64-x86_64-sqlite3 \
          mingw-w64-x86_64-cairo \
          mingw-w64-x86_64-pango
\`\`\`

## 🎯 Vérification

Pour vérifier que tout compile correctement :
\`\`\`bash
make clean && make 2>&1 | tee compile.log
\`\`\`

Si la compilation réussit, vous verrez :
\`\`\`
✓ Compilation réussie!
Exécutable créé: gestionstock.exe
\`\`\`

## 🔧 En cas de problème

1. **Vérifiez l'environnement** : Utilisez MSYS2 MinGW 64-bit
2. **Vérifiez GCC** : `gcc --version` (doit être ≥ 8.0)
3. **Vérifiez GTK4** : `pkg-config --modversion gtk4`
4. **Nettoyez** : `make clean` avant de recompiler

## 📱 Identifiants par défaut

- **Admin** : `admin123`
- **Employé** : `emp123`
