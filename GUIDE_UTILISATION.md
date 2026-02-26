# Guide d'Utilisation - GestionStock

## 🚀 Démarrage Rapide

### 1. Installation des Dépendances (MSYS2)

Ouvrez MSYS2 MinGW 64-bit et exécutez:

\`\`\`bash
pacman -S mingw-w64-x86_64-gtk4 \
          mingw-w64-x86_64-sqlite3 \
          mingw-w64-x86_64-cairo \
          mingw-w64-x86_64-pkg-config \
          mingw-w64-x86_64-gcc \
          make
\`\`\`

### 2. Compilation

\`\`\`bash
# Méthode recommandée
make -f Makefile.gtk

# Ou avec le script
chmod +x compile_gtk.sh
./compile_gtk.sh
\`\`\`

### 3. Lancement

\`\`\`bash
./GestionStockGTK.exe
\`\`\`

## 🔐 Connexion

### Comptes Disponibles

**Administrateur** (Accès complet):
- Mot de passe: `querty`
- Peut ajouter, modifier, supprimer des produits
- Peut enregistrer des ventes
- Peut générer des factures PDF
- Accès aux rapports

**Employé** (Lecture seule):
- Mot de passe: `azerty`
- Peut consulter les produits
- Peut consulter l'historique des ventes
- Pas d'accès aux modifications

## 📊 Tableau de Bord

Le tableau de bord affiche en temps réel:

1. **Produits en Stock**: Nombre total de produits
2. **Ventes du Jour**: Montant total des ventes d'aujourd'hui
3. **Valeur Totale**: Valeur de l'inventaire complet
4. **Alertes Stock**: Nombre de produits avec stock < 20 unités

### Actions Rapides
- **Ajouter un Produit** (Admin uniquement)
- **Nouvelle Vente** (Admin uniquement)
- **Voir les Produits** (Tous)

## 📦 Gestion des Produits

### Consulter les Produits

1. Cliquez sur **"📦 Produits"** dans le menu latéral
2. Utilisez la barre de recherche pour filtrer
3. Les produits s'affichent avec:
   - Code produit
   - Nom et catégorie
   - Prix unitaire
   - Stock disponible (avec badge coloré)
   - Date de péremption

### Badges de Stock
- 🟢 **Vert**: Stock suffisant (≥ 20 unités)
- 🟡 **Orange**: Stock faible (1-19 unités)
- 🔴 **Rouge**: Rupture de stock (0 unités)

### Ajouter un Produit (Admin)

1. Cliquez sur **"+ Ajouter un Produit"**
2. Remplissez le formulaire:
   - **Code produit*** (obligatoire, unique)
   - **Nom du produit*** (obligatoire)
   - **Catégorie** (optionnel)
   - **Prix unitaire** (obligatoire, > 0)
   - **Quantité en stock** (obligatoire)
   - **Date de péremption** (format: YYYY-MM-DD)
   - **Fournisseur** (optionnel)
3. Cliquez sur **"Enregistrer"**

### Modifier un Produit (Admin)

1. Trouvez le produit dans la liste
2. Cliquez sur **"Modifier"**
3. Modifiez les champs souhaités
4. Cliquez sur **"Enregistrer"**

### Supprimer un Produit (Admin)

1. Trouvez le produit dans la liste
2. Cliquez sur **"Suppr."**
3. Confirmez la suppression

⚠️ **Attention**: La suppression est définitive!

## 💰 Gestion des Ventes

### Consulter les Ventes

1. Cliquez sur **"💰 Ventes"** dans le menu latéral
2. L'historique complet s'affiche avec:
   - Date et heure de la vente
   - Produit vendu
   - Client (si renseigné)
   - Quantité
   - Prix unitaire
   - Total

### Enregistrer une Vente (Admin)

1. Cliquez sur **"+ Nouvelle Vente"**
2. Sélectionnez un produit dans la liste
   - Le stock disponible est affiché
   - Le prix unitaire s'affiche automatiquement
3. Entrez la quantité souhaitée
   - Le total se calcule automatiquement
4. Entrez le nom du client (optionnel)
5. Cliquez sur **"Enregistrer la Vente"**

### Vérifications Automatiques
- ✅ Stock suffisant avant validation
- ✅ Quantité > 0
- ✅ Mise à jour automatique du stock
- ✅ Enregistrement de la date/heure

### Générer une Facture PDF (Admin)

1. Dans la liste des ventes
2. Cliquez sur **"PDF"** pour la vente souhaitée
3. La facture est générée: `facture_XXXXXX.pdf`

#### Contenu de la Facture
- Logo et informations entreprise
- Numéro de facture unique
- Date de la vente
- Informations client
- Détails du produit vendu
- Calcul du total avec TVA
- Conditions de paiement

## 📈 Rapports (Admin uniquement)

Section en développement pour:
- Statistiques avancées
- Graphiques de ventes
- Analyse de l'inventaire
- Rapports personnalisés

## ⚙️ Paramètres

### Déconnexion

1. Cliquez sur votre nom d'utilisateur en haut à droite
2. Cliquez sur **"Déconnexion"**
3. Confirmez la déconnexion

## 🔍 Recherche

### Recherche de Produits

La recherche fonctionne sur:
- Code produit
- Nom du produit
- Catégorie

Tapez simplement dans la barre de recherche, les résultats s'affichent en temps réel.

## 💾 Sauvegarde des Données

### Base de Données

Toutes les données sont stockées dans: `gestionstock.db`

**Sauvegarde recommandée**:
\`\`\`bash
# Copier la base de données
cp gestionstock.db gestionstock_backup_$(date +%Y%m%d).db
\`\`\`

### Factures PDF

Les factures sont sauvegardées dans le dossier d'exécution:
- Format: `facture_XXXXXX.pdf`
- Archivez-les régulièrement

## 🐛 Résolution de Problèmes

### L'application ne démarre pas

1. Vérifiez que vous êtes dans MSYS2 MinGW 64-bit
2. Vérifiez les dépendances:
   \`\`\`bash
   pkg-config --exists gtk4 sqlite3 cairo
   \`\`\`
3. Recompilez:
   \`\`\`bash
   make clean && make -f Makefile.gtk
   \`\`\`

### Erreur de base de données

1. Supprimez la base de données:
   \`\`\`bash
   rm gestionstock.db
   \`\`\`
2. Relancez l'application (elle sera recréée)

### Facture PDF non générée

1. Vérifiez les permissions d'écriture
2. Vérifiez que Cairo est installé:
   \`\`\`bash
   pkg-config --modversion cairo-pdf
   \`\`\`

### Interface ne s'affiche pas correctement

1. Vérifiez que `src/style.css` existe
2. Relancez l'application

## 📝 Conseils d'Utilisation

### Pour les Administrateurs

1. **Inventaire régulier**: Vérifiez les alertes de stock
2. **Sauvegarde**: Copiez la base de données chaque semaine
3. **Factures**: Archivez les PDF mensuellement
4. **Péremption**: Surveillez les dates de péremption

### Pour les Employés

1. **Consultation**: Utilisez la recherche pour trouver rapidement
2. **Stock**: Informez l'admin des stocks faibles
3. **Ventes**: Consultez l'historique pour les clients

## 🎯 Raccourcis Clavier

- **Entrée**: Valider un formulaire
- **Échap**: Fermer un dialogue
- **Tab**: Naviguer entre les champs

## 📞 Support

Pour toute question ou problème:
1. Consultez `ANALYSE_ET_CORRECTIONS.md`
2. Vérifiez `README_GTK.md`
3. Consultez les logs dans le terminal

## 🔄 Mises à Jour

Pour mettre à jour l'application:
1. Sauvegardez votre base de données
2. Recompilez avec le nouveau code
3. Relancez l'application

Les données existantes seront préservées.
