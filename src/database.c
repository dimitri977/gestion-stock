#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

sqlite3 *db = NULL;

bool db_init(const char *db_path) {
    int rc = sqlite3_open(db_path, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Erreur d'ouverture de la base de données: %s\n", sqlite3_errmsg(db));
        return false;
    }
    return db_create_tables();
}

void db_close(void) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}

bool db_create_tables(void) {
    char *err_msg = NULL;
    
    const char *sql_products = 
        "CREATE TABLE IF NOT EXISTS produits ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "code TEXT UNIQUE NOT NULL,"
        "nom TEXT NOT NULL,"
        "categorie TEXT,"
        "prix_unitaire REAL NOT NULL,"
        "quantite_stock INTEGER NOT NULL,"
        "date_peremption TEXT,"
        "fournisseur TEXT"
        ");";
    
    const char *sql_sales = 
        "CREATE TABLE IF NOT EXISTS ventes ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "date TEXT NOT NULL,"
        "produit_id INTEGER NOT NULL,"
        "produit_nom TEXT NOT NULL,"
        "quantite INTEGER NOT NULL,"
        "prix_unitaire REAL NOT NULL,"
        "total REAL NOT NULL,"
        "client TEXT,"
        "vendeur_id INTEGER,"
        "vendeur_nom TEXT,"
        "FOREIGN KEY (produit_id) REFERENCES produits(id)"
        ");";
    
    int rc = sqlite3_exec(db, sql_products, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Erreur SQL: %s\n", err_msg);
        sqlite3_free(err_msg);
        return false;
    }
    
    rc = sqlite3_exec(db, sql_sales, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Erreur SQL: %s\n", err_msg);
        sqlite3_free(err_msg);
        return false;
    }
    
    return true;
}

bool db_add_product(Produit *produit) {
    const char *sql = "INSERT INTO produits (code, nom, categorie, prix_unitaire, quantite_stock, date_peremption, fournisseur) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?);";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Erreur de préparation: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, produit->code, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, produit->nom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, produit->categorie, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 4, produit->prix_unitaire);
    sqlite3_bind_int(stmt, 5, produit->quantite_stock);
    sqlite3_bind_text(stmt, 6, produit->date_peremption, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 7, produit->fournisseur, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Erreur d'insertion: %s\n", sqlite3_errmsg(db));
        return false;
    }
    
    produit->id = sqlite3_last_insert_rowid(db);
    return true;
}

bool db_update_product(Produit *produit) {
    const char *sql = "UPDATE produits SET code=?, nom=?, categorie=?, prix_unitaire=?, "
                      "quantite_stock=?, date_peremption=?, fournisseur=? WHERE id=?;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, produit->code, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, produit->nom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, produit->categorie, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 4, produit->prix_unitaire);
    sqlite3_bind_int(stmt, 5, produit->quantite_stock);
    sqlite3_bind_text(stmt, 6, produit->date_peremption, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 7, produit->fournisseur, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 8, produit->id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return (rc == SQLITE_DONE);
}

bool db_delete_product(int id) {
    const char *sql = "DELETE FROM produits WHERE id=?;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) return false;
    
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return (rc == SQLITE_DONE);
}

Produit* db_get_product(int id) {
    const char *sql = "SELECT * FROM produits WHERE id=?;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) return NULL;
    
    sqlite3_bind_int(stmt, 1, id);
    
    Produit *produit = NULL;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        produit = malloc(sizeof(Produit));
        if (produit) {
            produit->id = sqlite3_column_int(stmt, 0);
            
            const char *code = (const char*)sqlite3_column_text(stmt, 1);
            strncpy(produit->code, code ? code : "", sizeof(produit->code) - 1);
            produit->code[sizeof(produit->code) - 1] = '\0';
            
            const char *nom = (const char*)sqlite3_column_text(stmt, 2);
            strncpy(produit->nom, nom ? nom : "", sizeof(produit->nom) - 1);
            produit->nom[sizeof(produit->nom) - 1] = '\0';
            
            const char *categorie = (const char*)sqlite3_column_text(stmt, 3);
            strncpy(produit->categorie, categorie ? categorie : "", sizeof(produit->categorie) - 1);
            produit->categorie[sizeof(produit->categorie) - 1] = '\0';
            
            produit->prix_unitaire = sqlite3_column_double(stmt, 4);
            produit->quantite_stock = sqlite3_column_int(stmt, 5);
            
            const char *date_peremption = (const char*)sqlite3_column_text(stmt, 6);
            strncpy(produit->date_peremption, date_peremption ? date_peremption : "", sizeof(produit->date_peremption) - 1);
            produit->date_peremption[sizeof(produit->date_peremption) - 1] = '\0';
            
            const char *fournisseur = (const char*)sqlite3_column_text(stmt, 7);
            strncpy(produit->fournisseur, fournisseur ? fournisseur : "", sizeof(produit->fournisseur) - 1);
            produit->fournisseur[sizeof(produit->fournisseur) - 1] = '\0';
        }
    }
    
    sqlite3_finalize(stmt);
    return produit;
}

Produit* db_get_all_products(int *count) {
    const char *sql = "SELECT * FROM produits ORDER BY nom;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        *count = 0;
        return NULL;
    }
    
    int capacity = 100;
    Produit *produits = malloc(capacity * sizeof(Produit));
    if (!produits) {
        *count = 0;
        sqlite3_finalize(stmt);
        return NULL;
    }
    
    *count = 0;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*count >= capacity) {
            capacity *= 2;
            Produit *temp = realloc(produits, capacity * sizeof(Produit));
            if (!temp) {
                free(produits);
                *count = 0;
                sqlite3_finalize(stmt);
                return NULL;
            }
            produits = temp;
        }
        
        produits[*count].id = sqlite3_column_int(stmt, 0);
        
        const char *code = (const char*)sqlite3_column_text(stmt, 1);
        strncpy(produits[*count].code, code ? code : "", sizeof(produits[*count].code) - 1);
        produits[*count].code[sizeof(produits[*count].code) - 1] = '\0';
        
        const char *nom = (const char*)sqlite3_column_text(stmt, 2);
        strncpy(produits[*count].nom, nom ? nom : "", sizeof(produits[*count].nom) - 1);
        produits[*count].nom[sizeof(produits[*count].nom) - 1] = '\0';
        
        const char *categorie = (const char*)sqlite3_column_text(stmt, 3);
        strncpy(produits[*count].categorie, categorie ? categorie : "", sizeof(produits[*count].categorie) - 1);
        produits[*count].categorie[sizeof(produits[*count].categorie) - 1] = '\0';
        
        produits[*count].prix_unitaire = sqlite3_column_double(stmt, 4);
        produits[*count].quantite_stock = sqlite3_column_int(stmt, 5);
        
        const char *date_peremption = (const char*)sqlite3_column_text(stmt, 6);
        strncpy(produits[*count].date_peremption, date_peremption ? date_peremption : "", sizeof(produits[*count].date_peremption) - 1);
        produits[*count].date_peremption[sizeof(produits[*count].date_peremption) - 1] = '\0';
        
        const char *fournisseur = (const char*)sqlite3_column_text(stmt, 7);
        strncpy(produits[*count].fournisseur, fournisseur ? fournisseur : "", sizeof(produits[*count].fournisseur) - 1);
        produits[*count].fournisseur[sizeof(produits[*count].fournisseur) - 1] = '\0';
        
        (*count)++;
    }
    
    sqlite3_finalize(stmt);
    return produits;
}

Produit* db_search_products(const char *search_term, int *count) {
    const char *sql = "SELECT * FROM produits WHERE nom LIKE ? OR code LIKE ? OR categorie LIKE ? ORDER BY nom;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        *count = 0;
        return NULL;
    }
    
    char search_pattern[200];
    snprintf(search_pattern, sizeof(search_pattern), "%%%s%%", search_term);
    
    sqlite3_bind_text(stmt, 1, search_pattern, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, search_pattern, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, search_pattern, -1, SQLITE_TRANSIENT);
    
    int capacity = 100;
    Produit *produits = malloc(capacity * sizeof(Produit));
    if (!produits) {
        *count = 0;
        sqlite3_finalize(stmt);
        return NULL;
    }
    
    *count = 0;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*count >= capacity) {
            capacity *= 2;
            Produit *temp = realloc(produits, capacity * sizeof(Produit));
            if (!temp) {
                free(produits);
                *count = 0;
                sqlite3_finalize(stmt);
                return NULL;
            }
            produits = temp;
        }
        
        produits[*count].id = sqlite3_column_int(stmt, 0);
        
        const char *code = (const char*)sqlite3_column_text(stmt, 1);
        strncpy(produits[*count].code, code ? code : "", sizeof(produits[*count].code) - 1);
        produits[*count].code[sizeof(produits[*count].code) - 1] = '\0';
        
        const char *nom = (const char*)sqlite3_column_text(stmt, 2);
        strncpy(produits[*count].nom, nom ? nom : "", sizeof(produits[*count].nom) - 1);
        produits[*count].nom[sizeof(produits[*count].nom) - 1] = '\0';
        
        const char *categorie = (const char*)sqlite3_column_text(stmt, 3);
        strncpy(produits[*count].categorie, categorie ? categorie : "", sizeof(produits[*count].categorie) - 1);
        produits[*count].categorie[sizeof(produits[*count].categorie) - 1] = '\0';
        
        produits[*count].prix_unitaire = sqlite3_column_double(stmt, 4);
        produits[*count].quantite_stock = sqlite3_column_int(stmt, 5);
        
        const char *date_peremption = (const char*)sqlite3_column_text(stmt, 6);
        strncpy(produits[*count].date_peremption, date_peremption ? date_peremption : "", sizeof(produits[*count].date_peremption) - 1);
        produits[*count].date_peremption[sizeof(produits[*count].date_peremption) - 1] = '\0';
        
        const char *fournisseur = (const char*)sqlite3_column_text(stmt, 7);
        strncpy(produits[*count].fournisseur, fournisseur ? fournisseur : "", sizeof(produits[*count].fournisseur) - 1);
        produits[*count].fournisseur[sizeof(produits[*count].fournisseur) - 1] = '\0';
        
        (*count)++;
    }
    
    sqlite3_finalize(stmt);
    return produits;
}

bool db_add_sale(Vente *vente) {
    sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, NULL);
    
    const char *sql = "INSERT INTO ventes (date, produit_id, produit_nom, quantite, prix_unitaire, total, client, vendeur_id, vendeur_nom) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, vente->date, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, vente->produit_id);
    sqlite3_bind_text(stmt, 3, vente->produit_nom, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, vente->quantite);
    sqlite3_bind_double(stmt, 5, vente->prix_unitaire);
    sqlite3_bind_double(stmt, 6, vente->total);
    sqlite3_bind_text(stmt, 7, vente->client, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 8, vente->vendeur_id);
    sqlite3_bind_text(stmt, 9, vente->vendeur_nom, -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return false;
    }
    
    vente->id = sqlite3_last_insert_rowid(db);
    
    const char *sql_update = "UPDATE produits SET quantite_stock = quantite_stock - ? WHERE id = ?;";
    rc = sqlite3_prepare_v2(db, sql_update, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, vente->quantite);
    sqlite3_bind_int(stmt, 2, vente->produit_id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return false;
    }
    
    sqlite3_exec(db, "COMMIT;", NULL, NULL, NULL);
    return true;
}

Vente* db_get_all_sales(int *count) {
    const char *sql = "SELECT * FROM ventes ORDER BY date DESC, id DESC;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        *count = 0;
        return NULL;
    }
    
    int capacity = 100;
    Vente *ventes = malloc(capacity * sizeof(Vente));
    if (!ventes) {
        *count = 0;
        sqlite3_finalize(stmt);
        return NULL;
    }
    
    *count = 0;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*count >= capacity) {
            capacity *= 2;
            Vente *temp = realloc(ventes, capacity * sizeof(Vente));
            if (!temp) {
                free(ventes);
                *count = 0;
                sqlite3_finalize(stmt);
                return NULL;
            }
            ventes = temp;
        }
        
        ventes[*count].id = sqlite3_column_int(stmt, 0);
        
        const char *date = (const char*)sqlite3_column_text(stmt, 1);
        strncpy(ventes[*count].date, date ? date : "", sizeof(ventes[*count].date) - 1);
        ventes[*count].date[sizeof(ventes[*count].date) - 1] = '\0';
        
        ventes[*count].produit_id = sqlite3_column_int(stmt, 2);
        
        const char *produit_nom = (const char*)sqlite3_column_text(stmt, 3);
        strncpy(ventes[*count].produit_nom, produit_nom ? produit_nom : "", sizeof(ventes[*count].produit_nom) - 1);
        ventes[*count].produit_nom[sizeof(ventes[*count].produit_nom) - 1] = '\0';
        
        ventes[*count].quantite = sqlite3_column_int(stmt, 4);
        ventes[*count].prix_unitaire = sqlite3_column_double(stmt, 5);
        ventes[*count].total = sqlite3_column_double(stmt, 6);
        
        const char *client = (const char*)sqlite3_column_text(stmt, 7);
        strncpy(ventes[*count].client, client ? client : "", sizeof(ventes[*count].client) - 1);
        ventes[*count].client[sizeof(ventes[*count].client) - 1] = '\0';
        
        ventes[*count].vendeur_id = sqlite3_column_int(stmt, 8);
        
        const char *vendeur_nom = (const char*)sqlite3_column_text(stmt, 9);
        if (vendeur_nom) {
            strncpy(ventes[*count].vendeur_nom, vendeur_nom, sizeof(ventes[*count].vendeur_nom) - 1);
            ventes[*count].vendeur_nom[sizeof(ventes[*count].vendeur_nom) - 1] = '\0';
        } else {
            ventes[*count].vendeur_nom[0] = '\0';
        }
        
        (*count)++;
    }
    
    sqlite3_finalize(stmt);
    return ventes;
}

Vente* db_get_sales_by_date(const char *date, int *count) {
    const char *sql = "SELECT * FROM ventes WHERE date = ? ORDER BY id DESC;";
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        *count = 0;
        return NULL;
    }
    
    sqlite3_bind_text(stmt, 1, date, -1, SQLITE_STATIC);
    
    int capacity = 50;
    Vente *ventes = malloc(capacity * sizeof(Vente));
    if (!ventes) {
        *count = 0;
        sqlite3_finalize(stmt);
        return NULL;
    }
    
    *count = 0;
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*count >= capacity) {
            capacity *= 2;
            Vente *temp = realloc(ventes, capacity * sizeof(Vente));
            if (!temp) {
                free(ventes);
                *count = 0;
                sqlite3_finalize(stmt);
                return NULL;
            }
            ventes = temp;
        }
        
        ventes[*count].id = sqlite3_column_int(stmt, 0);
        
        const char *date_text = (const char*)sqlite3_column_text(stmt, 1);
        strncpy(ventes[*count].date, date_text ? date_text : "", sizeof(ventes[*count].date) - 1);
        ventes[*count].date[sizeof(ventes[*count].date) - 1] = '\0';
        
        ventes[*count].produit_id = sqlite3_column_int(stmt, 2);
        
        const char *produit_nom = (const char*)sqlite3_column_text(stmt, 3);
        strncpy(ventes[*count].produit_nom, produit_nom ? produit_nom : "", sizeof(ventes[*count].produit_nom) - 1);
        ventes[*count].produit_nom[sizeof(ventes[*count].produit_nom) - 1] = '\0';
        
        ventes[*count].quantite = sqlite3_column_int(stmt, 4);
        ventes[*count].prix_unitaire = sqlite3_column_double(stmt, 5);
        ventes[*count].total = sqlite3_column_double(stmt, 6);
        
        const char *client = (const char*)sqlite3_column_text(stmt, 7);
        strncpy(ventes[*count].client, client ? client : "", sizeof(ventes[*count].client) - 1);
        ventes[*count].client[sizeof(ventes[*count].client) - 1] = '\0';
        
        ventes[*count].vendeur_id = sqlite3_column_int(stmt, 8);
        
        const char *vendeur_nom = (const char*)sqlite3_column_text(stmt, 9);
        if (vendeur_nom) {
            strncpy(ventes[*count].vendeur_nom, vendeur_nom, sizeof(ventes[*count].vendeur_nom) - 1);
            ventes[*count].vendeur_nom[sizeof(ventes[*count].vendeur_nom) - 1] = '\0';
        } else {
            ventes[*count].vendeur_nom[0] = '\0';
        }
        
        (*count)++;
    }
    
    sqlite3_finalize(stmt);
    return ventes;
}
