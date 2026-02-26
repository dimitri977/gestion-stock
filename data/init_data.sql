-- Sample products data for GestionStock
-- Categories: Alimentaire, Boissons, Hygiène, Électronique, Papeterie

-- Alimentaire
INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) VALUES
('ALI001', 'Riz Basmati 1kg', 'Alimentaire', 2500, 150, '2026-12-31', 'Distributeur Afrique'),
('ALI002', 'Huile de Palme 1L', 'Alimentaire', 1800, 200, '2025-08-15', 'Huilerie Tropicale'),
('ALI003', 'Farine de Blé 1kg', 'Alimentaire', 1200, 300, '2025-06-30', 'Minoterie Moderne'),
('ALI004', 'Sucre Cristallisé 1kg', 'Alimentaire', 1500, 250, '2027-01-01', 'Sucrerie Nationale'),
('ALI005', 'Pâtes Alimentaires 500g', 'Alimentaire', 800, 180, '2026-03-20', 'Pasta Plus'),
('ALI006', 'Lait en Poudre 400g', 'Alimentaire', 3500, 120, '2025-09-10', 'Laiterie Premium'),
('ALI007', 'Tomate Concentrée 400g', 'Alimentaire', 900, 220, '2025-11-25', 'Conserverie du Sud'),
('ALI008', 'Sardines en Boîte', 'Alimentaire', 1100, 160, '2026-07-18', 'Pêcheries Océan'),
('ALI009', 'Haricots Rouges 1kg', 'Alimentaire', 1600, 140, '2026-10-05', 'Légumineuses Bio'),
('ALI010', 'Maïs en Grains 1kg', 'Alimentaire', 1300, 190, '2025-12-12', 'Céréales d\'Or'),
('ALI011', 'Café Moulu 250g', 'Alimentaire', 2800, 95, '2025-07-22', 'Café des Plantations'),
('ALI012', 'Thé Vert 100g', 'Alimentaire', 1500, 110, '2026-04-30', 'Thés du Monde'),
('ALI013', 'Chocolat en Poudre 500g', 'Alimentaire', 3200, 85, '2025-10-08', 'Cacao Royal'),
('ALI014', 'Biscuits Assortis 400g', 'Alimentaire', 1800, 130, '2025-08-28', 'Biscuiterie Moderne'),
('ALI015', 'Confiture Fraise 350g', 'Alimentaire', 2100, 75, '2025-09-15', 'Fruits Confits');

-- Boissons
INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) VALUES
('BOI001', 'Eau Minérale 1.5L', 'Boissons', 500, 400, '2026-06-30', 'Sources Naturelles'),
('BOI002', 'Jus d\'Orange 1L', 'Boissons', 1200, 180, '2025-07-20', 'Jus Tropicaux'),
('BOI003', 'Coca-Cola 1.5L', 'Boissons', 1500, 250, '2025-12-31', 'Boissons Gazeuses SA'),
('BOI004', 'Sprite 1.5L', 'Boissons', 1500, 220, '2025-12-31', 'Boissons Gazeuses SA'),
('BOI005', 'Fanta Orange 1.5L', 'Boissons', 1500, 200, '2025-12-31', 'Boissons Gazeuses SA'),
('BOI006', 'Jus de Mangue 1L', 'Boissons', 1300, 150, '2025-08-10', 'Jus Tropicaux'),
('BOI007', 'Jus d\'Ananas 1L', 'Boissons', 1300, 140, '2025-08-10', 'Jus Tropicaux'),
('BOI008', 'Limonade 1L', 'Boissons', 800, 190, '2025-11-15', 'Rafraîchissements Plus'),
('BOI009', 'Thé Glacé Citron 1L', 'Boissons', 1100, 160, '2025-09-25', 'Boissons Froides'),
('BOI010', 'Boisson Énergétique 250ml', 'Boissons', 1800, 120, '2026-02-28', 'Energy Boost'),
('BOI011', 'Lait Frais 1L', 'Boissons', 1400, 100, '2025-06-15', 'Laiterie du Matin'),
('BOI012', 'Yaourt à Boire 500ml', 'Boissons', 1600, 90, '2025-06-20', 'Laiterie du Matin'),
('BOI013', 'Sirop de Grenadine 750ml', 'Boissons', 2200, 70, '2026-12-31', 'Sirops Artisanaux'),
('BOI014', 'Vin de Palme 1L', 'Boissons', 2500, 60, '2025-07-30', 'Vins Traditionnels'),
('BOI015', 'Bière Locale 65cl', 'Boissons', 1200, 300, '2025-10-31', 'Brasserie Nationale');

-- Hygiène
INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) VALUES
('HYG001', 'Savon de Marseille 200g', 'Hygiène', 800, 250, '2027-12-31', 'Savonnerie Moderne'),
('HYG002', 'Dentifrice 75ml', 'Hygiène', 1500, 180, '2026-08-30', 'Hygiène Dentaire Plus'),
('HYG003', 'Shampoing 400ml', 'Hygiène', 2200, 150, '2026-05-15', 'Cosmétiques Beauté'),
('HYG004', 'Gel Douche 500ml', 'Hygiène', 2500, 140, '2026-06-20', 'Cosmétiques Beauté'),
('HYG005', 'Déodorant Spray 150ml', 'Hygiène', 2800, 120, '2026-09-10', 'Fraîcheur & Co'),
('HYG006', 'Papier Toilette 12 rouleaux', 'Hygiène', 3500, 200, '2028-12-31', 'Papeterie Hygiène'),
('HYG007', 'Serviettes Hygiéniques x20', 'Hygiène', 2000, 160, '2027-03-31', 'Hygiène Féminine'),
('HYG008', 'Couches Bébé Taille 3 x40', 'Hygiène', 8500, 90, '2026-12-31', 'Bébé Confort'),
('HYG009', 'Lessive en Poudre 1kg', 'Hygiène', 3200, 170, '2027-06-30', 'Lessive Éclatante'),
('HYG010', 'Eau de Javel 1L', 'Hygiène', 1200, 220, '2026-11-30', 'Produits Ménagers'),
('HYG011', 'Liquide Vaisselle 750ml', 'Hygiène', 1800, 190, '2026-10-15', 'Vaisselle Propre'),
('HYG012', 'Éponges x5', 'Hygiène', 1000, 150, '2027-12-31', 'Accessoires Ménage'),
('HYG013', 'Brosse à Dents', 'Hygiène', 600, 200, '2027-12-31', 'Hygiène Dentaire Plus'),
('HYG014', 'Coton-Tiges x200', 'Hygiène', 1200, 130, '2027-12-31', 'Soins Quotidiens'),
('HYG015', 'Crème Hydratante 250ml', 'Hygiène', 3500, 100, '2026-07-20', 'Cosmétiques Beauté');

-- Électronique
INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) VALUES
('ELE001', 'Piles AA x4', 'Électronique', 2000, 300, '2028-12-31', 'Énergie Portable'),
('ELE002', 'Piles AAA x4', 'Électronique', 1800, 280, '2028-12-31', 'Énergie Portable'),
('ELE003', 'Chargeur USB 2A', 'Électronique', 5000, 80, '2030-12-31', 'Tech Accessories'),
('ELE004', 'Câble USB-C 1m', 'Électronique', 2500, 150, '2030-12-31', 'Tech Accessories'),
('ELE005', 'Écouteurs Filaires', 'Électronique', 3500, 120, '2030-12-31', 'Audio Plus'),
('ELE006', 'Lampe LED 12W', 'Électronique', 4500, 100, '2030-12-31', 'Éclairage Moderne'),
('ELE007', 'Multiprise 4 Prises', 'Électronique', 6000, 70, '2030-12-31', 'Électricité Pro'),
('ELE008', 'Rallonge Électrique 3m', 'Électronique', 4000, 90, '2030-12-31', 'Électricité Pro'),
('ELE009', 'Adaptateur Universel', 'Électronique', 3000, 110, '2030-12-31', 'Tech Accessories'),
('ELE010', 'Clé USB 32GB', 'Électronique', 8000, 60, '2030-12-31', 'Stockage Digital'),
('ELE011', 'Souris Optique USB', 'Électronique', 5500, 85, '2030-12-31', 'Informatique Plus'),
('ELE012', 'Clavier USB', 'Électronique', 12000, 50, '2030-12-31', 'Informatique Plus'),
('ELE013', 'Webcam HD', 'Électronique', 25000, 30, '2030-12-31', 'Vidéo Tech'),
('ELE014', 'Haut-parleur Bluetooth', 'Électronique', 18000, 45, '2030-12-31', 'Audio Plus'),
('ELE015', 'Powerbank 10000mAh', 'Électronique', 15000, 55, '2030-12-31', 'Énergie Portable');

-- Papeterie
INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) VALUES
('PAP001', 'Cahier 100 Pages', 'Papeterie', 1200, 200, '2030-12-31', 'Fournitures Scolaires'),
('PAP002', 'Stylo Bille Bleu x10', 'Papeterie', 2000, 150, '2030-12-31', 'Écriture Facile'),
('PAP003', 'Crayon à Papier x12', 'Papeterie', 1500, 180, '2030-12-31', 'Écriture Facile'),
('PAP004', 'Gomme Blanche', 'Papeterie', 300, 250, '2030-12-31', 'Fournitures Scolaires'),
('PAP005', 'Taille-Crayon Métal', 'Papeterie', 500, 200, '2030-12-31', 'Fournitures Scolaires'),
('PAP006', 'Règle 30cm', 'Papeterie', 600, 170, '2030-12-31', 'Géométrie Pro'),
('PAP007', 'Compas Scolaire', 'Papeterie', 2500, 90, '2030-12-31', 'Géométrie Pro'),
('PAP008', 'Équerre 21cm', 'Papeterie', 800, 140, '2030-12-31', 'Géométrie Pro'),
('PAP009', 'Rapporteur 180°', 'Papeterie', 700, 130, '2030-12-31', 'Géométrie Pro'),
('PAP010', 'Ciseaux Scolaires', 'Papeterie', 1500, 110, '2030-12-31', 'Fournitures Scolaires'),
('PAP011', 'Colle Liquide 100ml', 'Papeterie', 1000, 160, '2030-12-31', 'Adhésifs Plus'),
('PAP012', 'Scotch Transparent', 'Papeterie', 800, 180, '2030-12-31', 'Adhésifs Plus'),
('PAP013', 'Agrafeuse + Agrafes', 'Papeterie', 3500, 70, '2030-12-31', 'Bureau Moderne'),
('PAP014', 'Perforatrice', 'Papeterie', 4000, 60, '2030-12-31', 'Bureau Moderne'),
('PAP015', 'Classeur A4', 'Papeterie', 2500, 100, '2030-12-31', 'Archivage Pro'),
('PAP016', 'Pochettes Plastique x100', 'Papeterie', 3000, 80, '2030-12-31', 'Archivage Pro'),
('PAP017', 'Marqueurs Couleur x12', 'Papeterie', 4500, 95, '2030-12-31', 'Écriture Facile'),
('PAP018', 'Surligneurs x4', 'Papeterie', 2000, 120, '2030-12-31', 'Écriture Facile'),
('PAP019', 'Bloc-Notes A4', 'Papeterie', 1800, 140, '2030-12-31', 'Papier Plus'),
('PAP020', 'Enveloppes x50', 'Papeterie', 2500, 100, '2030-12-31', 'Courrier Pro');
