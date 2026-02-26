#include "ui_products.h"
#include "database.h"
#include "auth.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global widgets
static GtkWidget *products_list_box = NULL;
static GtkWidget *search_entry = NULL;
static GtkWidget *main_container = NULL;

// Product form dialog
typedef struct {
    GtkWidget *dialog;
    GtkWidget *code_entry;
    GtkWidget *nom_entry;
    GtkWidget *categorie_entry;
    GtkWidget *prix_entry;
    GtkWidget *quantite_entry;
    GtkWidget *date_entry;
    GtkWidget *fournisseur_entry;
    int product_id;  // 0 for new product, >0 for edit
} ProductDialog;

static void on_save_product_clicked(GtkButton *button, gpointer user_data) {
    ProductDialog *pd = (ProductDialog *)user_data;
    
    // Get values from entries
    Produit produit;
    produit.id = pd->product_id;
    
    const char *code_text = gtk_editable_get_text(GTK_EDITABLE(pd->code_entry));
    const char *nom_text = gtk_editable_get_text(GTK_EDITABLE(pd->nom_entry));
    const char *cat_text = gtk_editable_get_text(GTK_EDITABLE(pd->categorie_entry));
    const char *date_text = gtk_editable_get_text(GTK_EDITABLE(pd->date_entry));
    const char *fourn_text = gtk_editable_get_text(GTK_EDITABLE(pd->fournisseur_entry));
    const char *prix_text = gtk_editable_get_text(GTK_EDITABLE(pd->prix_entry));
    const char *qty_text = gtk_editable_get_text(GTK_EDITABLE(pd->quantite_entry));
    
    strncpy(produit.code, code_text ? code_text : "", sizeof(produit.code) - 1);
    produit.code[sizeof(produit.code) - 1] = '\0';
    
    strncpy(produit.nom, nom_text ? nom_text : "", sizeof(produit.nom) - 1);
    produit.nom[sizeof(produit.nom) - 1] = '\0';
    
    strncpy(produit.categorie, cat_text ? cat_text : "", sizeof(produit.categorie) - 1);
    produit.categorie[sizeof(produit.categorie) - 1] = '\0';
    
    strncpy(produit.date_peremption, date_text ? date_text : "", sizeof(produit.date_peremption) - 1);
    produit.date_peremption[sizeof(produit.date_peremption) - 1] = '\0';
    
    strncpy(produit.fournisseur, fourn_text ? fourn_text : "", sizeof(produit.fournisseur) - 1);
    produit.fournisseur[sizeof(produit.fournisseur) - 1] = '\0';
    
    produit.prix_unitaire = prix_text ? atof(prix_text) : 0.0;
    produit.quantite_stock = qty_text ? atoi(qty_text) : 0;
    
    // Validate
    if (strlen(produit.code) == 0 || strlen(produit.nom) == 0) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur: Le code et le nom sont obligatoires");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(pd->dialog), NULL, NULL, NULL);
        return;
    }
    
    if (produit.prix_unitaire <= 0) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur: Le prix doit etre superieur a 0");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(pd->dialog), NULL, NULL, NULL);
        return;
    }
    
    if (produit.quantite_stock < 0) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur: La quantite ne peut pas etre negative");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(pd->dialog), NULL, NULL, NULL);
        return;
    }
    
    // Save to database
    bool success;
    if (pd->product_id == 0) {
        success = db_add_product(&produit);
    } else {
        success = db_update_product(&produit);
    }
    
    if (success) {
        ui_products_refresh();
        
        GtkAlertDialog *success_dialog = gtk_alert_dialog_new(
            pd->product_id == 0 ? "Produit ajoute avec succes!" : "Produit modifie avec succes!");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(success_dialog, buttons);
        gtk_alert_dialog_choose(success_dialog, NULL, NULL, NULL, NULL);
        
        gtk_window_destroy(GTK_WINDOW(pd->dialog));
        g_free(pd);
    } else {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur lors de l'enregistrement du produit");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(pd->dialog), NULL, NULL, NULL);
    }
}

static void show_product_dialog(int product_id) {
    ProductDialog *pd = g_malloc(sizeof(ProductDialog));
    pd->product_id = product_id;
    
    // Create dialog window
    pd->dialog = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(pd->dialog), 
                        product_id == 0 ? "Ajouter un Produit" : "Modifier le Produit");
    gtk_window_set_default_size(GTK_WINDOW(pd->dialog), 500, 600);
    gtk_window_set_modal(GTK_WINDOW(pd->dialog), TRUE);
    
    // Main container
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_window_set_child(GTK_WINDOW(pd->dialog), main_box);
    
    // Form container
    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_margin_start(form_box, 24);
    gtk_widget_set_margin_end(form_box, 24);
    gtk_widget_set_margin_top(form_box, 24);
    gtk_widget_set_margin_bottom(form_box, 24);
    gtk_box_append(GTK_BOX(main_box), form_box);
    
    // Code
    GtkWidget *code_label = gtk_label_new("Code produit *");
    gtk_widget_set_halign(code_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), code_label);
    
    pd->code_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->code_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->code_entry);
    
    // Nom
    GtkWidget *nom_label = gtk_label_new("Nom du produit *");
    gtk_widget_set_halign(nom_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), nom_label);
    
    pd->nom_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->nom_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->nom_entry);
    
    // Categorie
    GtkWidget *cat_label = gtk_label_new("Categorie");
    gtk_widget_set_halign(cat_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), cat_label);
    
    pd->categorie_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->categorie_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->categorie_entry);
    
    // Prix
    GtkWidget *prix_label = gtk_label_new("Prix unitaire (FCFA)");
    gtk_widget_set_halign(prix_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), prix_label);
    
    pd->prix_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->prix_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->prix_entry);
    
    // Quantite
    GtkWidget *qty_label = gtk_label_new("Quantite en stock");
    gtk_widget_set_halign(qty_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), qty_label);
    
    pd->quantite_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->quantite_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->quantite_entry);
    
    // Date peremption
    GtkWidget *date_label = gtk_label_new("Date de peremption (YYYY-MM-DD)");
    gtk_widget_set_halign(date_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), date_label);
    
    pd->date_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->date_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->date_entry);
    
    // Fournisseur
    GtkWidget *fourn_label = gtk_label_new("Fournisseur");
    gtk_widget_set_halign(fourn_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), fourn_label);
    
    pd->fournisseur_entry = gtk_entry_new();
    gtk_widget_add_css_class(pd->fournisseur_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), pd->fournisseur_entry);
    
    // Load existing product data if editing
    if (product_id > 0) {
        Produit *produit = db_get_product(product_id);
        if (produit) {
            gtk_editable_set_text(GTK_EDITABLE(pd->code_entry), produit->code);
            gtk_editable_set_text(GTK_EDITABLE(pd->nom_entry), produit->nom);
            gtk_editable_set_text(GTK_EDITABLE(pd->categorie_entry), produit->categorie);
            
            char prix_str[20];
            snprintf(prix_str, sizeof(prix_str), "%.0f", produit->prix_unitaire);
            gtk_editable_set_text(GTK_EDITABLE(pd->prix_entry), prix_str);
            
            char qty_str[20];
            snprintf(qty_str, sizeof(qty_str), "%d", produit->quantite_stock);
            gtk_editable_set_text(GTK_EDITABLE(pd->quantite_entry), qty_str);
            
            gtk_editable_set_text(GTK_EDITABLE(pd->date_entry), produit->date_peremption);
            gtk_editable_set_text(GTK_EDITABLE(pd->fournisseur_entry), produit->fournisseur);
            
            free(produit);
        }
    }
    
    // Buttons
    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_halign(button_box, GTK_ALIGN_END);
    gtk_widget_set_margin_top(button_box, 16);
    gtk_box_append(GTK_BOX(form_box), button_box);
    
    GtkWidget *cancel_btn = gtk_button_new_with_label("Annuler");
    gtk_widget_add_css_class(cancel_btn, "btn-secondary");
    g_signal_connect_swapped(cancel_btn, "clicked", G_CALLBACK(gtk_window_destroy), pd->dialog);
    gtk_box_append(GTK_BOX(button_box), cancel_btn);
    
    GtkWidget *save_btn = gtk_button_new_with_label("Enregistrer");
    gtk_widget_add_css_class(save_btn, "btn-primary");
    g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_product_clicked), pd);
    gtk_box_append(GTK_BOX(button_box), save_btn);
    
    // Show dialog
    gtk_widget_set_visible(pd->dialog, TRUE);
}

static void on_edit_clicked(GtkButton *button, gpointer user_data) {
    int product_id = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(button), "product-id"));
    show_product_dialog(product_id);
}

static void on_delete_response(GObject *source, GAsyncResult *result, gpointer user_data) {
    GtkAlertDialog *dialog = GTK_ALERT_DIALOG(source);
    int product_id = GPOINTER_TO_INT(user_data);
    
    int response = gtk_alert_dialog_choose_finish(dialog, result, NULL);
    
    if (response == 0) { // Yes
        if (db_delete_product(product_id)) {
            ui_products_refresh();
            
            GtkAlertDialog *success_dialog = gtk_alert_dialog_new("Produit supprime avec succes!");
            const char *buttons[] = {"OK", NULL};
            gtk_alert_dialog_set_buttons(success_dialog, buttons);
            gtk_alert_dialog_choose(success_dialog, NULL, NULL, NULL, NULL);
        } else {
            GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur lors de la suppression du produit");
            const char *buttons[] = {"OK", NULL};
            gtk_alert_dialog_set_buttons(error_dialog, buttons);
            gtk_alert_dialog_choose(error_dialog, NULL, NULL, NULL, NULL);
        }
    }
}

static void on_delete_clicked(GtkButton *button, gpointer user_data) {
    int product_id = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(button), "product-id"));
    
    GtkAlertDialog *dialog = gtk_alert_dialog_new("Voulez-vous vraiment supprimer ce produit?");
    const char *buttons[] = {"Oui", "Non", NULL};
    gtk_alert_dialog_set_buttons(dialog, buttons);
    gtk_alert_dialog_set_default_button(dialog, 1);
    gtk_alert_dialog_set_cancel_button(dialog, 1);
    
    gtk_alert_dialog_choose(dialog, NULL, NULL, on_delete_response, GINT_TO_POINTER(product_id));
}

// Create product row widget
static GtkWidget* create_product_row(Produit *produit) {
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_add_css_class(row, "product-row");
    gtk_widget_set_margin_start(row, 16);
    gtk_widget_set_margin_end(row, 16);
    gtk_widget_set_margin_top(row, 12);
    gtk_widget_set_margin_bottom(row, 12);
    
    // Code
    GtkWidget *code_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(code_box, 100, -1);
    GtkWidget *code_label = gtk_label_new(produit->code);
    gtk_widget_add_css_class(code_label, "product-code");
    gtk_widget_set_halign(code_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(code_box), code_label);
    gtk_box_append(GTK_BOX(row), code_box);
    
    // Name and category
    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_hexpand(info_box, TRUE);
    
    GtkWidget *nom_label = gtk_label_new(produit->nom);
    gtk_widget_add_css_class(nom_label, "product-name");
    gtk_widget_set_halign(nom_label, GTK_ALIGN_START);
    gtk_label_set_ellipsize(GTK_LABEL(nom_label), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(info_box), nom_label);
    
    GtkWidget *cat_label = gtk_label_new(produit->categorie);
    gtk_widget_add_css_class(cat_label, "text-muted");
    gtk_widget_set_halign(cat_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(info_box), cat_label);
    
    gtk_box_append(GTK_BOX(row), info_box);
    
    // Price
    GtkWidget *prix_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(prix_box, 120, -1);
    char prix_text[50];
    snprintf(prix_text, sizeof(prix_text), "%.0f FCFA", produit->prix_unitaire);
    GtkWidget *prix_label = gtk_label_new(prix_text);
    gtk_widget_add_css_class(prix_label, "product-price");
    gtk_widget_set_halign(prix_label, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(prix_box), prix_label);
    gtk_box_append(GTK_BOX(row), prix_box);
    
    // Stock
    GtkWidget *stock_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(stock_box, 100, -1);
    
    char stock_text[50];
    snprintf(stock_text, sizeof(stock_text), "%d unites", produit->quantite_stock);
    GtkWidget *stock_label = gtk_label_new(stock_text);
    gtk_widget_set_halign(stock_label, GTK_ALIGN_CENTER);
    
    // Stock badge
    if (produit->quantite_stock == 0) {
        gtk_widget_add_css_class(stock_label, "badge-danger");
    } else if (produit->quantite_stock < 20) {
        gtk_widget_add_css_class(stock_label, "badge-warning");
    } else {
        gtk_widget_add_css_class(stock_label, "badge-success");
    }
    
    gtk_box_append(GTK_BOX(stock_box), stock_label);
    gtk_box_append(GTK_BOX(row), stock_box);
    
    // Expiration date
    GtkWidget *date_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(date_box, 120, -1);
    GtkWidget *date_label = gtk_label_new(produit->date_peremption);
    gtk_widget_add_css_class(date_label, "text-muted");
    gtk_widget_set_halign(date_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(date_box), date_label);
    gtk_box_append(GTK_BOX(row), date_box);
    
    // Actions (only for admin)
    if (auth_has_role(ROLE_ADMIN)) {
        GtkWidget *actions_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
        gtk_widget_set_size_request(actions_box, 150, -1);
        
        GtkWidget *edit_btn = gtk_button_new_with_label("Modifier");
        gtk_widget_add_css_class(edit_btn, "btn-secondary");
        gtk_widget_set_size_request(edit_btn, 80, 32);
        g_object_set_data(G_OBJECT(edit_btn), "product-id", GINT_TO_POINTER(produit->id));
        g_signal_connect(edit_btn, "clicked", G_CALLBACK(on_edit_clicked), NULL);
        gtk_box_append(GTK_BOX(actions_box), edit_btn);
        
        GtkWidget *delete_btn = gtk_button_new_with_label("Suppr.");
        gtk_widget_add_css_class(delete_btn, "btn-danger");
        gtk_widget_set_size_request(delete_btn, 60, 32);
        g_object_set_data(G_OBJECT(delete_btn), "product-id", GINT_TO_POINTER(produit->id));
        g_signal_connect(delete_btn, "clicked", G_CALLBACK(on_delete_clicked), NULL);
        gtk_box_append(GTK_BOX(actions_box), delete_btn);
        
        gtk_box_append(GTK_BOX(row), actions_box);
    }
    
    return row;
}

// Refresh products list
void ui_products_refresh(void) {
    if (!products_list_box) return;
    
    // Clear existing items
    GtkWidget *child = gtk_widget_get_first_child(products_list_box);
    while (child) {
        GtkWidget *next = gtk_widget_get_next_sibling(child);
        gtk_box_remove(GTK_BOX(products_list_box), child);
        child = next;
    }
    
    // Get search term
    const char *search_term = "";
    if (search_entry) {
        search_term = gtk_editable_get_text(GTK_EDITABLE(search_entry));
    }
    
    // Load products
    int count = 0;
    Produit *produits = NULL;
    
    if (search_term && strlen(search_term) > 0) {
        produits = db_search_products(search_term, &count);
    } else {
        produits = db_get_all_products(&count);
    }
    
    if (count == 0 || !produits) {
        GtkWidget *empty_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
        gtk_widget_set_valign(empty_box, GTK_ALIGN_CENTER);
        gtk_widget_set_margin_top(empty_box, 60);
        gtk_widget_set_margin_bottom(empty_box, 60);
        
        GtkWidget *empty_icon = gtk_label_new("📦");
        gtk_label_set_markup(GTK_LABEL(empty_icon), "<span size='48000'>📦</span>");
        gtk_box_append(GTK_BOX(empty_box), empty_icon);
        
        GtkWidget *empty_text = gtk_label_new("Aucun produit trouvé");
        gtk_widget_add_css_class(empty_text, "text-muted");
        gtk_box_append(GTK_BOX(empty_box), empty_text);
        
        gtk_box_append(GTK_BOX(products_list_box), empty_box);
    } else {
        // Add header row
        GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
        gtk_widget_add_css_class(header, "table-header");
        gtk_widget_set_margin_start(header, 16);
        gtk_widget_set_margin_end(header, 16);
        gtk_widget_set_margin_top(header, 8);
        gtk_widget_set_margin_bottom(header, 8);
        
        GtkWidget *h1 = gtk_label_new("Code");
        gtk_widget_set_size_request(h1, 100, -1);
        gtk_widget_set_halign(h1, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(header), h1);
        
        GtkWidget *h2 = gtk_label_new("Produit");
        gtk_widget_set_hexpand(h2, TRUE);
        gtk_widget_set_halign(h2, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(header), h2);
        
        GtkWidget *h3 = gtk_label_new("Prix");
        gtk_widget_set_size_request(h3, 120, -1);
        gtk_widget_set_halign(h3, GTK_ALIGN_END);
        gtk_box_append(GTK_BOX(header), h3);
        
        GtkWidget *h4 = gtk_label_new("Stock");
        gtk_widget_set_size_request(h4, 100, -1);
        gtk_widget_set_halign(h4, GTK_ALIGN_CENTER);
        gtk_box_append(GTK_BOX(header), h4);
        
        GtkWidget *h5 = gtk_label_new("Péremption");
        gtk_widget_set_size_request(h5, 120, -1);
        gtk_widget_set_halign(h5, GTK_ALIGN_CENTER);
        gtk_box_append(GTK_BOX(header), h5);
        
        if (auth_has_role(ROLE_ADMIN)) {
            GtkWidget *h6 = gtk_label_new("Actions");
            gtk_widget_set_size_request(h6, 150, -1);
            gtk_widget_set_halign(h6, GTK_ALIGN_CENTER);
            gtk_box_append(GTK_BOX(header), h6);
        }
        
        gtk_box_append(GTK_BOX(products_list_box), header);
        
        // Add product rows
        for (int i = 0; i < count; i++) {
            GtkWidget *row = create_product_row(&produits[i]);
            gtk_box_append(GTK_BOX(products_list_box), row);
        }
        
        free(produits);
    }
}

// Search entry changed
static void on_search_changed(GtkSearchEntry *entry, gpointer user_data) {
    ui_products_refresh();
}

// Add product button clicked
static void on_add_product_clicked(GtkButton *button, gpointer user_data) {
    show_product_dialog(0);
}

// Create products page
GtkWidget* ui_products_create_page(void) {
    main_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    
    // Toolbar
    GtkWidget *toolbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_add_css_class(toolbar, "toolbar");
    gtk_widget_set_margin_start(toolbar, 24);
    gtk_widget_set_margin_end(toolbar, 24);
    gtk_widget_set_margin_top(toolbar, 24);
    gtk_widget_set_margin_bottom(toolbar, 16);
    gtk_box_append(GTK_BOX(main_container), toolbar);
    
    // Title
    GtkWidget *title_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_hexpand(title_box, TRUE);
    
    GtkWidget *title = gtk_label_new("Gestion des Produits");
    gtk_widget_add_css_class(title, "page-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(title_box), title);
    
    GtkWidget *subtitle = gtk_label_new("Consultez et gérez votre inventaire");
    gtk_widget_add_css_class(subtitle, "text-muted");
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(title_box), subtitle);
    
    gtk_box_append(GTK_BOX(toolbar), title_box);
    
    // Search
    search_entry = gtk_search_entry_new();
    gtk_widget_set_size_request(search_entry, 300, -1);
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(search_entry), "Rechercher un produit...");
    g_signal_connect(search_entry, "search-changed", G_CALLBACK(on_search_changed), NULL);
    gtk_box_append(GTK_BOX(toolbar), search_entry);
    
    // Add button (admin only)
    if (auth_has_role(ROLE_ADMIN)) {
        GtkWidget *add_btn = gtk_button_new_with_label("+ Ajouter un Produit");
        gtk_widget_add_css_class(add_btn, "btn-primary");
        g_signal_connect(add_btn, "clicked", G_CALLBACK(on_add_product_clicked), NULL);
        gtk_box_append(GTK_BOX(toolbar), add_btn);
    }
    
    // Products list container with scroll
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_NEVER,
                                   GTK_POLICY_AUTOMATIC);
    gtk_box_append(GTK_BOX(main_container), scroll);
    
    // Products list
    products_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(products_list_box, "products-list");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), products_list_box);
    
    // Load initial products
    ui_products_refresh();
    
    return main_container;
}
