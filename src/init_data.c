#include "init_data.h"
#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool init_sample_data(void) {
    // Check if data already exists
    int count = 0;
    Produit *existing = db_get_all_products(&count);
    if (existing) {
        free(existing);
    }
    
    if (count > 0) {
        printf("Base de donnees deja initialisee avec %d produits\n", count);
        return true;
    }
    
    printf("Initialisation de la base de donnees avec des donnees de test...\n");
    
    // Sample products data
    Produit produits[] = {
        // Alimentaire
        {0, "ALI001", "Riz Basmati 1kg", "Alimentaire", 2500, 150, "2026-12-31", "Distributeur Afrique"},
        {0, "ALI002", "Huile de Palme 1L", "Alimentaire", 1800, 200, "2025-08-15", "Huilerie Tropicale"},
        {0, "ALI003", "Farine de Ble 1kg", "Alimentaire", 1200, 300, "2025-06-30", "Minoterie Moderne"},
        {0, "ALI004", "Sucre Cristallise 1kg", "Alimentaire", 1500, 250, "2027-01-01", "Sucrerie Nationale"},
        {0, "ALI005", "Pates Alimentaires 500g", "Alimentaire", 800, 180, "2026-03-20", "Pasta Plus"},
        {0, "ALI006", "Lait en Poudre 400g", "Alimentaire", 3500, 120, "2025-09-10", "Laiterie Premium"},
        {0, "ALI007", "Tomate Concentree 400g", "Alimentaire", 900, 220, "2025-11-25", "Conserverie du Sud"},
        {0, "ALI008", "Sardines en Boite", "Alimentaire", 1100, 160, "2026-07-18", "Pecheries Ocean"},
        {0, "ALI009", "Haricots Rouges 1kg", "Alimentaire", 1600, 140, "2026-10-05", "Legumineuses Bio"},
        {0, "ALI010", "Mais en Grains 1kg", "Alimentaire", 1300, 190, "2025-12-12", "Cereales d'Or"},
        {0, "ALI011", "Cafe Moulu 250g", "Alimentaire", 2800, 95, "2025-07-22", "Cafe des Plantations"},
        {0, "ALI012", "The Vert 100g", "Alimentaire", 1500, 110, "2026-04-30", "Thes du Monde"},
        {0, "ALI013", "Chocolat en Poudre 500g", "Alimentaire", 3200, 85, "2025-10-08", "Cacao Royal"},
        {0, "ALI014", "Biscuits Assortis 400g", "Alimentaire", 1800, 130, "2025-08-28", "Biscuiterie Moderne"},
        {0, "ALI015", "Confiture Fraise 350g", "Alimentaire", 2100, 75, "2025-09-15", "Fruits Confits"},
        
        // Boissons
        {0, "BOI001", "Eau Minerale 1.5L", "Boissons", 500, 400, "2026-06-30", "Sources Naturelles"},
        {0, "BOI002", "Jus d'Orange 1L", "Boissons", 1200, 180, "2025-07-20", "Jus Tropicaux"},
        {0, "BOI003", "Coca-Cola 1.5L", "Boissons", 1500, 250, "2025-12-31", "Boissons Gazeuses SA"},
        {0, "BOI004", "Sprite 1.5L", "Boissons", 1500, 220, "2025-12-31", "Boissons Gazeuses SA"},
        {0, "BOI005", "Fanta Orange 1.5L", "Boissons", 1500, 200, "2025-12-31", "Boissons Gazeuses SA"},
        {0, "BOI006", "Jus de Mangue 1L", "Boissons", 1300, 150, "2025-08-10", "Jus Tropicaux"},
        {0, "BOI007", "Jus d'Ananas 1L", "Boissons", 1300, 140, "2025-08-10", "Jus Tropicaux"},
        {0, "BOI008", "Limonade 1L", "Boissons", 800, 190, "2025-11-15", "Rafraichissements Plus"},
        {0, "BOI009", "The Glace Citron 1L", "Boissons", 1100, 160, "2025-09-25", "Boissons Froides"},
        {0, "BOI010", "Boisson Energetique 250ml", "Boissons", 1800, 120, "2026-02-28", "Energy Boost"},
        {0, "BOI011", "Lait Frais 1L", "Boissons", 1400, 100, "2025-06-15", "Laiterie du Matin"},
        {0, "BOI012", "Yaourt a Boire 500ml", "Boissons", 1600, 90, "2025-06-20", "Laiterie du Matin"},
        {0, "BOI013", "Sirop de Grenadine 750ml", "Boissons", 2200, 70, "2026-12-31", "Sirops Artisanaux"},
        {0, "BOI014", "Vin de Palme 1L", "Boissons", 2500, 60, "2025-07-30", "Vins Traditionnels"},
        {0, "BOI015", "Biere Locale 65cl", "Boissons", 1200, 300, "2025-10-31", "Brasserie Nationale"},
        
        // Hygiene
        {0, "HYG001", "Savon de Marseille 200g", "Hygiene", 800, 250, "2027-12-31", "Savonnerie Moderne"},
        {0, "HYG002", "Dentifrice 75ml", "Hygiene", 1500, 180, "2026-08-30", "Hygiene Dentaire Plus"},
        {0, "HYG003", "Shampoing 400ml", "Hygiene", 2200, 150, "2026-05-15", "Cosmetiques Beaute"},
        {0, "HYG004", "Gel Douche 500ml", "Hygiene", 2500, 140, "2026-06-20", "Cosmetiques Beaute"},
        {0, "HYG005", "Deodorant Spray 150ml", "Hygiene", 2800, 120, "2026-09-10", "Fraicheur & Co"},
        {0, "HYG006", "Papier Toilette 12 rouleaux", "Hygiene", 3500, 200, "2028-12-31", "Papeterie Hygiene"},
        {0, "HYG007", "Serviettes Hygieniques x20", "Hygiene", 2000, 160, "2027-03-31", "Hygiene Feminine"},
        {0, "HYG008", "Couches Bebe Taille 3 x40", "Hygiene", 8500, 90, "2026-12-31", "Bebe Confort"},
        {0, "HYG009", "Lessive en Poudre 1kg", "Hygiene", 3200, 170, "2027-06-30", "Lessive Eclatante"},
        {0, "HYG010", "Eau de Javel 1L", "Hygiene", 1200, 220, "2026-11-30", "Produits Menagers"},
        {0, "HYG011", "Liquide Vaisselle 750ml", "Hygiene", 1800, 190, "2026-10-15", "Vaisselle Propre"},
        {0, "HYG012", "Eponges x5", "Hygiene", 1000, 150, "2027-12-31", "Accessoires Menage"},
        {0, "HYG013", "Brosse a Dents", "Hygiene", 600, 200, "2027-12-31", "Hygiene Dentaire Plus"},
        {0, "HYG014", "Coton-Tiges x200", "Hygiene", 1200, 130, "2027-12-31", "Soins Quotidiens"},
        {0, "HYG015", "Creme Hydratante 250ml", "Hygiene", 3500, 100, "2026-07-20", "Cosmetiques Beaute"},
        
        // Electronique
        {0, "ELE001", "Piles AA x4", "Electronique", 2000, 300, "2028-12-31", "Energie Portable"},
        {0, "ELE002", "Piles AAA x4", "Electronique", 1800, 280, "2028-12-31", "Energie Portable"},
        {0, "ELE003", "Chargeur USB 2A", "Electronique", 5000, 80, "2030-12-31", "Tech Accessories"},
        {0, "ELE004", "Cable USB-C 1m", "Electronique", 2500, 150, "2030-12-31", "Tech Accessories"},
        {0, "ELE005", "Ecouteurs Filaires", "Electronique", 3500, 120, "2030-12-31", "Audio Plus"},
        {0, "ELE006", "Lampe LED 12W", "Electronique", 4500, 100, "2030-12-31", "Eclairage Moderne"},
        {0, "ELE007", "Multiprise 4 Prises", "Electronique", 6000, 70, "2030-12-31", "Electricite Pro"},
        {0, "ELE008", "Rallonge Electrique 3m", "Electronique", 4000, 90, "2030-12-31", "Electricite Pro"},
        {0, "ELE009", "Adaptateur Universel", "Electronique", 3000, 110, "2030-12-31", "Tech Accessories"},
        {0, "ELE010", "Cle USB 32GB", "Electronique", 8000, 60, "2030-12-31", "Stockage Digital"},
        {0, "ELE011", "Souris Optique USB", "Electronique", 5500, 85, "2030-12-31", "Informatique Plus"},
        {0, "ELE012", "Clavier USB", "Electronique", 12000, 50, "2030-12-31", "Informatique Plus"},
        {0, "ELE013", "Webcam HD", "Electronique", 25000, 30, "2030-12-31", "Video Tech"},
        {0, "ELE014", "Haut-parleur Bluetooth", "Electronique", 18000, 45, "2030-12-31", "Audio Plus"},
        {0, "ELE015", "Powerbank 10000mAh", "Electronique", 15000, 55, "2030-12-31", "Energie Portable"},
        
        // Papeterie
        {0, "PAP001", "Cahier 100 Pages", "Papeterie", 1200, 200, "2030-12-31", "Fournitures Scolaires"},
        {0, "PAP002", "Stylo Bille Bleu x10", "Papeterie", 2000, 150, "2030-12-31", "Ecriture Facile"},
        {0, "PAP003", "Crayon a Papier x12", "Papeterie", 1500, 180, "2030-12-31", "Ecriture Facile"},
        {0, "PAP004", "Gomme Blanche", "Papeterie", 300, 250, "2030-12-31", "Fournitures Scolaires"},
        {0, "PAP005", "Taille-Crayon Metal", "Papeterie", 500, 200, "2030-12-31", "Fournitures Scolaires"},
        {0, "PAP006", "Regle 30cm", "Papeterie", 600, 170, "2030-12-31", "Geometrie Pro"},
        {0, "PAP007", "Compas Scolaire", "Papeterie", 2500, 90, "2030-12-31", "Geometrie Pro"},
        {0, "PAP008", "Equerre 21cm", "Papeterie", 800, 140, "2030-12-31", "Geometrie Pro"},
        {0, "PAP009", "Rapporteur 180", "Papeterie", 700, 130, "2030-12-31", "Geometrie Pro"},
        {0, "PAP010", "Ciseaux Scolaires", "Papeterie", 1500, 110, "2030-12-31", "Fournitures Scolaires"},
        {0, "PAP011", "Colle Liquide 100ml", "Papeterie", 1000, 160, "2030-12-31", "Adhesifs Plus"},
        {0, "PAP012", "Scotch Transparent", "Papeterie", 800, 180, "2030-12-31", "Adhesifs Plus"},
        {0, "PAP013", "Agrafeuse + Agrafes", "Papeterie", 3500, 70, "2030-12-31", "Bureau Moderne"},
        {0, "PAP014", "Perforatrice", "Papeterie", 4000, 60, "2030-12-31", "Bureau Moderne"},
        {0, "PAP015", "Classeur A4", "Papeterie", 2500, 100, "2030-12-31", "Archivage Pro"},
        {0, "PAP016", "Pochettes Plastique x100", "Papeterie", 3000, 80, "2030-12-31", "Archivage Pro"},
        {0, "PAP017", "Marqueurs Couleur x12", "Papeterie", 4500, 95, "2030-12-31", "Ecriture Facile"},
        {0, "PAP018", "Surligneurs x4", "Papeterie", 2000, 120, "2030-12-31", "Ecriture Facile"},
        {0, "PAP019", "Bloc-Notes A4", "Papeterie", 1800, 140, "2030-12-31", "Papier Plus"},
        {0, "PAP020", "Enveloppes x50", "Papeterie", 2500, 100, "2030-12-31", "Courrier Pro"}
    };
    
    int total_products = sizeof(produits) / sizeof(Produit);
    int success_count = 0;
    
    for (int i = 0; i < total_products; i++) {
        if (db_add_product(&produits[i])) {
            success_count++;
        } else {
            fprintf(stderr, "Erreur lors de l'ajout du produit: %s\n", produits[i].nom);
        }
    }
    
    printf("Initialisation terminee: %d/%d produits ajoutes\n", success_count, total_products);
    
    // Add some sample sales
    Vente ventes[] = {
        {0, "2025-01-15", 1, "Riz Basmati 1kg", 5, 2500, 12500, "Restaurant Le Palmier", 1, "Administrateur"},
        {0, "2025-01-15", 3, "Farine de Ble 1kg", 10, 1200, 12000, "Boulangerie Moderne", 1, "Administrateur"},
        {0, "2025-01-16", 16, "Eau Minerale 1.5L", 24, 500, 12000, "Hotel Grand Plaza", 2, "Employe"},
        {0, "2025-01-16", 18, "Coca-Cola 1.5L", 12, 1500, 18000, "Epicerie du Coin", 2, "Employe"},
        {0, "2025-01-17", 31, "Savon de Marseille 200g", 20, 800, 16000, "", 1, "Administrateur"},
        {0, "2025-01-17", 46, "Piles AA x4", 8, 2000, 16000, "Boutique Electronique", 2, "Employe"},
        {0, "2025-01-18", 61, "Cahier 100 Pages", 30, 1200, 36000, "Ecole Primaire Centrale", 1, "Administrateur"},
        {0, "2025-01-18", 62, "Stylo Bille Bleu x10", 15, 2000, 30000, "Ecole Primaire Centrale", 2, "Employe"}
    };
    
    int total_sales = sizeof(ventes) / sizeof(Vente);
    int sales_success = 0;
    
    for (int i = 0; i < total_sales; i++) {
        if (db_add_sale(&ventes[i])) {
            sales_success++;
        }
    }
    
    printf("Ventes de test ajoutees: %d/%d\n", sales_success, total_sales);
    
    return success_count > 0;
}
