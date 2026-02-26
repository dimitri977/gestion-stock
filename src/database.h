#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <stdbool.h>

// Database connection
extern sqlite3 *db;

// Product structure
typedef struct {
    int id;
    char code[50];
    char nom[100];
    char categorie[50];
    double prix_unitaire;
    int quantite_stock;
    char date_peremption[20];
    char fournisseur[100];
} Produit;

// Sale structure
typedef struct {
    int id;
    char date[20];
    int produit_id;
    char produit_nom[100];
    int quantite;
    double prix_unitaire;
    double total;
    char client[100];
    int vendeur_id;
    char vendeur_nom[50];
} Vente;

// Database functions
bool db_init(const char *db_path);
void db_close(void);
bool db_create_tables(void);

// Product functions
bool db_add_product(Produit *produit);
bool db_update_product(Produit *produit);
bool db_delete_product(int id);
Produit* db_get_product(int id);
Produit* db_get_all_products(int *count);
Produit* db_search_products(const char *search_term, int *count);

// Sales functions
bool db_add_sale(Vente *vente);
Vente* db_get_all_sales(int *count);
Vente* db_get_sales_by_date(const char *date, int *count);

#endif // DATABASE_H
