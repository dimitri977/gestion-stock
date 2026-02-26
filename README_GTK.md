# GestionStock - Application GTK4

Application professionnelle de gestion de stock avec interface graphique moderne.

## Fonctionnalités

### Pour les Administrateurs (mot de passe: `querty`)
- 📊 Tableau de bord avec statistiques en temps réel
- 📦 Gestion complète des produits (ajout, modification, suppression)
- 💰 Gestion des ventes avec génération de factures PDF
- 📈 Rapports et statistiques détaillés
- 🔍 Recherche avancée de produits
- 📄 Génération automatique de factures PDF

### Pour les Employés (mot de passe: `azerty`)
- 📦 Consultation des produits en stock
- 💰 Consultation de l'historique des ventes
- 🔍 Recherche de produits

## Prérequis (MSYS2)

Installez les dépendances nécessaires dans MSYS2 :

\`\`\`bash
pacman -S mingw-w64-x86_64-gtk4 mingw-w64-x86_64-sqlite3 mingw-w64-x86_64-cairo mingw-w64-x86_64-pkg-config mingw-w64-x86_64-gcc make
\`\`\`

## Compilation

### Méthode 1 : Avec Make
\`\`\`bash
make -f Makefile.gtk
\`\`\`

### Méthode 2 : Compilation directe
\`\`\`bash
gcc -o GestionStockGTK.exe src/*.c `pkg-config --cflags --libs gtk4 sqlite3 cairo cairo-pdf` -Wall -g
\`\`\`

### Méthode 3 : Script de compilation
Double-cliquez sur `compile_gtk.bat` (Windows)

## Exécution

\`\`\`bash
./GestionStockGTK.exe
\`\`\`

## Première utilisation

Au premier lancement, l'application :
1. Crée automatiquement la base de données SQLite
2. Initialise des données de test (100+ produits)
3. Affiche l'écran de connexion

### Comptes par défaut

**Administrateur :**
- Mot de passe : `querty`
- Accès complet à toutes les fonctionnalités

**Employé :**
- Mot de passe : `azerty`
- Accès en lecture seule

## Structure du projet

\`\`\`
gestionstock2/
├── src/
│   ├── main.c              # Point d'entrée de l'application
│   ├── database.c/h        # Gestion de la base de données SQLite
│   ├── auth.c/h            # Système d'authentification
│   ├── ui_login.c/h        # Interface de connexion
│   ├── ui_main.c/h         # Fenêtre principale et navigation
│   ├── ui_products.c/h     # Interface de gestion des produits
│   ├── ui_sales.c/h        # Interface de gestion des ventes
│   ├── pdf_invoice.c/h     # Génération de factures PDF
│   ├── init_data.c/h       # Initialisation des données de test
│   └── style.css           # Styles CSS pour l'interface
├── Makefile.gtk            # Makefile pour GTK4
├── compile_gtk.bat         # Script de compilation Windows
└── README_GTK.md           # Ce fichier

\`\`\`

## Utilisation

### Navigation
- Utilisez la barre latérale pour naviguer entre les sections
- Cliquez sur votre nom d'utilisateur pour voir vos informations
- Bouton "Déconnexion" pour se déconnecter

### Gestion des produits (Admin uniquement)
1. Allez dans "Produits"
2. Utilisez la barre de recherche pour filtrer
3. Cliquez sur "Ajouter un Produit" pour créer un nouveau produit
4. Utilisez "Modifier" ou "Supprimer" sur chaque ligne

### Gestion des ventes (Admin uniquement)
1. Allez dans "Ventes"
2. Cliquez sur "Nouvelle Vente" pour enregistrer une vente
3. Cliquez sur "PDF" pour générer une facture

### Génération de factures
- Les factures sont générées au format PDF
- Fichiers sauvegardés : `facture_XXXXXX.pdf`
- Format professionnel avec logo et informations complètes

## Données de test

L'application inclut 100+ produits répartis en 5 catégories :
- 🍚 Alimentaire (15 produits)
- 🥤 Boissons (15 produits)
- 🧼 Hygiène (15 produits)
- 🔌 Électronique (15 produits)
- 📝 Papeterie (20 produits)

## Nettoyage

### Supprimer les fichiers compilés
\`\`\`bash
make -f Makefile.gtk clean
\`\`\`

### Réinitialiser la base de données
\`\`\`bash
make -f Makefile.gtk clean-data
\`\`\`

## Technologies utilisées

- **GTK4** : Interface graphique moderne
- **SQLite3** : Base de données légère et performante
- **Cairo** : Génération de PDF professionnels
- **C** : Langage de programmation système

## Design

L'application utilise un design moderne avec :
- Palette de couleurs professionnelle (violet/bleu)
- Interface responsive et intuitive
- Icônes emoji pour une meilleure lisibilité
- Animations et transitions fluides
- Badges de statut colorés pour le stock

## Support

Pour toute question ou problème :
1. Vérifiez que toutes les dépendances sont installées
2. Assurez-vous d'utiliser MSYS2 MinGW 64-bit
3. Vérifiez les permissions d'écriture dans le dossier

## Licence

Application développée pour la gestion de stock professionnelle.
