# Nouveau Design GTK4 - Thème Moderne Cyan/Teal

## Vue d'ensemble

Votre application GestionStock a été complètement redesignée avec un thème moderne et professionnel inspiré de l'image de référence fournie, mais avec une palette de couleurs cyan/teal unique.

## Caractéristiques du Design

### Palette de Couleurs
- **Couleur Principale**: Cyan (#06b6d4) et Bleu Ciel (#0ea5e9)
- **Arrière-plan**: Bleu Marine Foncé (#0a1929, #0f1729)
- **Accents**: Vert Émeraude (#10b981) pour les succès, Rouge (#ef4444) pour les alertes
- **Texte**: Blanc (#ffffff) et Gris Ardoise (#94a3b8)

### Éléments de Design Modernes

#### 1. Dégradés Subtils
- Tous les éléments principaux utilisent des dégradés linéaires pour un look premium
- Les cartes ont des dégradés de fond avec transparence pour un effet de profondeur

#### 2. Effets de Verre (Glassmorphism)
- `backdrop-filter: blur(10px)` sur les cartes et formulaires
- Bordures semi-transparentes avec des couleurs cyan
- Ombres portées multiples pour la profondeur

#### 3. Animations Fluides
- Transitions avec `cubic-bezier(0.4, 0, 0.2, 1)` pour des mouvements naturels
- Effets de survol avec `transform: translateY()` et `translateX()`
- Ombres dynamiques qui s'agrandissent au survol

#### 4. Typographie Moderne
- Poids de police variés (500-800) pour la hiérarchie
- Espacement des lettres ajusté pour la lisibilité
- Tailles de police cohérentes et proportionnelles

#### 5. Composants en Forme de Pilule
- Badges de statut arrondis avec bordures
- Boutons avec coins arrondis (10-12px)
- Cartes avec coins très arrondis (16-24px)

### Pages Redesignées

#### Page de Connexion
- Formulaire central avec effet de verre
- Dégradé de fond animé
- Bouton de connexion avec ombre cyan brillante
- Informations d'accès dans une carte séparée

#### Fenêtre Principale
- En-tête avec dégradé cyan horizontal
- Barre latérale avec navigation moderne
- Boutons de navigation avec état actif en dégradé
- Zone de contenu avec fond sombre

#### Tableau de Bord
- Cartes de statistiques avec effets de survol
- Dégradés subtils sur les cartes
- Icônes et valeurs colorées
- Actions rapides avec boutons colorés

#### Gestion des Produits
- Liste en style carte avec bordures gauches colorées
- Badges de code produit en cyan
- Badges de stock colorés (vert/orange/rouge)
- Effets de survol avec translation

#### Gestion des Ventes
- Lignes de vente avec fond semi-transparent
- Total en vert émeraude
- Boutons PDF avec style secondaire
- Formulaire de nouvelle vente moderne

### Différences avec l'Image de Référence

L'image de référence utilise un thème bleu/violet, tandis que votre nouvelle application utilise:
- **Cyan/Teal** au lieu de Bleu/Violet
- **Fond plus sombre** (#0a1929 vs bleu moyen)
- **Dégradés plus subtils** pour un look professionnel
- **Effets de verre** pour la modernité
- **Animations fluides** pour l'interactivité

## Compilation

Pour voir le nouveau design, compilez simplement l'application:

\`\`\`bash
./build.sh
\`\`\`

ou

\`\`\`bash
make
./gestionstock.exe
\`\`\`

## Personnalisation

Vous pouvez facilement personnaliser les couleurs en modifiant `src/style.css`:
- Remplacez `#06b6d4` (cyan) par votre couleur principale
- Remplacez `#0ea5e9` (bleu ciel) par votre couleur secondaire
- Ajustez `#0a1929` (fond) pour un thème plus clair ou plus foncé

Le design est entièrement responsive et s'adapte à toutes les tailles d'écran!
