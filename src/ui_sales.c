#include "ui_sales.h"
#include "database.h"
#include "auth.h"
#include "pdf_invoice.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global widgets
static GtkWidget *sales_list_box = NULL;
static GtkWidget *main_container = NULL;

static void show_new_sale_dialog(void);

static void on_pdf_error_response(GObject *source, GAsyncResult *result, gpointer user_data) {
    GtkAlertDialog *dialog = GTK_ALERT_DIALOG(source);
    gtk_alert_dialog_choose_finish(dialog, result, NULL);
}

static void on_pdf_success_response(GObject *source, GAsyncResult *result, gpointer user_data) {
    GtkAlertDialog *dialog = GTK_ALERT_DIALOG(source);
    gtk_alert_dialog_choose_finish(dialog, result, NULL);
}

// PDF button clicked
static void on_pdf_clicked(GtkButton *button, gpointer user_data) {
    int sale_id = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(button), "sale-id"));
    
    // Get sale from database
    int count = 0;
    Vente *ventes = db_get_all_sales(&count);
    
    Vente *sale = NULL;
    for (int i = 0; i < count; i++) {
        if (ventes[i].id == sale_id) {
            sale = &ventes[i];
            break;
        }
    }
    
    if (!sale) {
        free(ventes);
        
        GtkAlertDialog *dialog = gtk_alert_dialog_new("Erreur: Vente introuvable");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(dialog, buttons);
        gtk_alert_dialog_choose(dialog, NULL, NULL, on_pdf_error_response, NULL);
        return;
    }
    
    // Generate PDF filename
    char *filename = pdf_get_invoice_filename(sale_id);
    
    // Generate PDF
    if (pdf_generate_invoice(sale, filename)) {
        char message[200];
        snprintf(message, sizeof(message), "Facture generee avec succes:\n%s", filename);
        
        GtkAlertDialog *dialog = gtk_alert_dialog_new(message);
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(dialog, buttons);
        gtk_alert_dialog_choose(dialog, NULL, NULL, on_pdf_success_response, NULL);
    } else {
        GtkAlertDialog *dialog = gtk_alert_dialog_new("Erreur lors de la generation de la facture PDF");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(dialog, buttons);
        gtk_alert_dialog_choose(dialog, NULL, NULL, on_pdf_error_response, NULL);
    }
    
    free(filename);
    free(ventes);
}

// Create sale row widget
static GtkWidget* create_sale_row(Vente *vente) {
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_widget_add_css_class(row, "sale-row");
    gtk_widget_set_margin_start(row, 16);
    gtk_widget_set_margin_end(row, 16);
    gtk_widget_set_margin_top(row, 12);
    gtk_widget_set_margin_bottom(row, 12);
    
    // Date
    GtkWidget *date_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(date_box, 120, -1);
    GtkWidget *date_label = gtk_label_new(vente->date);
    gtk_widget_add_css_class(date_label, "sale-date");
    gtk_widget_set_halign(date_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(date_box), date_label);
    gtk_box_append(GTK_BOX(row), date_box);
    
    // Product name
    GtkWidget *product_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_hexpand(product_box, TRUE);
    
    GtkWidget *product_label = gtk_label_new(vente->produit_nom);
    gtk_widget_add_css_class(product_label, "sale-product");
    gtk_widget_set_halign(product_label, GTK_ALIGN_START);
    gtk_label_set_ellipsize(GTK_LABEL(product_label), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(product_box), product_label);
    
    if (strlen(vente->client) > 0) {
        char client_text[150];
        snprintf(client_text, sizeof(client_text), "Client: %s", vente->client);
        GtkWidget *client_label = gtk_label_new(client_text);
        gtk_widget_add_css_class(client_label, "text-muted");
        gtk_widget_set_halign(client_label, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(product_box), client_label);
    }
    
    gtk_box_append(GTK_BOX(row), product_box);
    
    // Quantity
    GtkWidget *qty_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(qty_box, 100, -1);
    
    char qty_text[50];
    snprintf(qty_text, sizeof(qty_text), "%d unites", vente->quantite);
    GtkWidget *qty_label = gtk_label_new(qty_text);
    gtk_widget_set_halign(qty_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(qty_box), qty_label);
    gtk_box_append(GTK_BOX(row), qty_box);
    
    // Unit price
    GtkWidget *prix_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(prix_box, 120, -1);
    
    char prix_text[50];
    snprintf(prix_text, sizeof(prix_text), "%.0f FCFA", vente->prix_unitaire);
    GtkWidget *prix_label = gtk_label_new(prix_text);
    gtk_widget_add_css_class(prix_label, "text-muted");
    gtk_widget_set_halign(prix_label, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(prix_box), prix_label);
    gtk_box_append(GTK_BOX(row), prix_box);
    
    // Total
    GtkWidget *total_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_size_request(total_box, 140, -1);
    
    char total_text[50];
    snprintf(total_text, sizeof(total_text), "%.0f FCFA", vente->total);
    GtkWidget *total_label = gtk_label_new(total_text);
    gtk_widget_add_css_class(total_label, "sale-total");
    gtk_widget_set_halign(total_label, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(total_box), total_label);
    gtk_box_append(GTK_BOX(row), total_box);
    
    // PDF button (admin only)
    if (auth_has_role(ROLE_ADMIN)) {
        GtkWidget *pdf_btn = gtk_button_new_with_label("PDF");
        gtk_widget_add_css_class(pdf_btn, "btn-secondary");
        gtk_widget_set_size_request(pdf_btn, 60, 32);
        g_object_set_data(G_OBJECT(pdf_btn), "sale-id", GINT_TO_POINTER(vente->id));
        g_signal_connect(pdf_btn, "clicked", G_CALLBACK(on_pdf_clicked), NULL);
        gtk_box_append(GTK_BOX(row), pdf_btn);
    }
    
    return row;
}

// Refresh sales list
void ui_sales_refresh(void) {
    if (!sales_list_box) return;
    
    // Clear existing items
    GtkWidget *child = gtk_widget_get_first_child(sales_list_box);
    while (child) {
        GtkWidget *next = gtk_widget_get_next_sibling(child);
        gtk_box_remove(GTK_BOX(sales_list_box), child);
        child = next;
    }
    
    // Load sales
    int count = 0;
    Vente *ventes = db_get_all_sales(&count);
    
    if (count == 0 || !ventes) {
        GtkWidget *empty_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
        gtk_widget_set_valign(empty_box, GTK_ALIGN_CENTER);
        gtk_widget_set_margin_top(empty_box, 60);
        gtk_widget_set_margin_bottom(empty_box, 60);
        
        GtkWidget *empty_icon = gtk_label_new("💰");
        gtk_label_set_markup(GTK_LABEL(empty_icon), "<span size='48000'>💰</span>");
        gtk_box_append(GTK_BOX(empty_box), empty_icon);
        
        GtkWidget *empty_text = gtk_label_new("Aucune vente enregistree");
        gtk_widget_add_css_class(empty_text, "text-muted");
        gtk_box_append(GTK_BOX(empty_box), empty_text);
        
        gtk_box_append(GTK_BOX(sales_list_box), empty_box);
    } else {
        // Add header row
        GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
        gtk_widget_add_css_class(header, "table-header");
        gtk_widget_set_margin_start(header, 16);
        gtk_widget_set_margin_end(header, 16);
        gtk_widget_set_margin_top(header, 8);
        gtk_widget_set_margin_bottom(header, 8);
        
        GtkWidget *h1 = gtk_label_new("Date");
        gtk_widget_set_size_request(h1, 120, -1);
        gtk_widget_set_halign(h1, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(header), h1);
        
        GtkWidget *h2 = gtk_label_new("Produit");
        gtk_widget_set_hexpand(h2, TRUE);
        gtk_widget_set_halign(h2, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(header), h2);
        
        GtkWidget *h3 = gtk_label_new("Quantite");
        gtk_widget_set_size_request(h3, 100, -1);
        gtk_widget_set_halign(h3, GTK_ALIGN_CENTER);
        gtk_box_append(GTK_BOX(header), h3);
        
        GtkWidget *h4 = gtk_label_new("Prix Unit.");
        gtk_widget_set_size_request(h4, 120, -1);
        gtk_widget_set_halign(h4, GTK_ALIGN_END);
        gtk_box_append(GTK_BOX(header), h4);
        
        GtkWidget *h5 = gtk_label_new("Total");
        gtk_widget_set_size_request(h5, 140, -1);
        gtk_widget_set_halign(h5, GTK_ALIGN_END);
        gtk_box_append(GTK_BOX(header), h5);
        
        if (auth_has_role(ROLE_ADMIN)) {
            GtkWidget *h6 = gtk_label_new("Facture");
            gtk_widget_set_size_request(h6, 60, -1);
            gtk_widget_set_halign(h6, GTK_ALIGN_CENTER);
            gtk_box_append(GTK_BOX(header), h6);
        }
        
        gtk_box_append(GTK_BOX(sales_list_box), header);
        
        // Add sale rows
        for (int i = 0; i < count; i++) {
            GtkWidget *row = create_sale_row(&ventes[i]);
            gtk_box_append(GTK_BOX(sales_list_box), row);
        }
        
        free(ventes);
    }
}

// New sale button clicked
static void on_new_sale_clicked(GtkButton *button, gpointer user_data) {
    show_new_sale_dialog();
}

// Create sales page
GtkWidget* ui_sales_create_page(void) {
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
    
    GtkWidget *title = gtk_label_new("Gestion des Ventes");
    gtk_widget_add_css_class(title, "page-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(title_box), title);
    
    GtkWidget *subtitle = gtk_label_new("Consultez l'historique des ventes");
    gtk_widget_add_css_class(subtitle, "text-muted");
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(title_box), subtitle);
    
    gtk_box_append(GTK_BOX(toolbar), title_box);
    
    if (auth_has_role(ROLE_ADMIN) || auth_has_role(ROLE_EMPLOYEE)) {
        GtkWidget *new_sale_btn = gtk_button_new_with_label("+ Nouvelle Vente");
        gtk_widget_add_css_class(new_sale_btn, "btn-success");
        g_signal_connect(new_sale_btn, "clicked", G_CALLBACK(on_new_sale_clicked), NULL);
        gtk_box_append(GTK_BOX(toolbar), new_sale_btn);
    }
    
    // Sales list container with scroll
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_NEVER,
                                   GTK_POLICY_AUTOMATIC);
    gtk_box_append(GTK_BOX(main_container), scroll);
    
    // Sales list
    sales_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(sales_list_box, "sales-list");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), sales_list_box);
    
    // Load initial sales
    ui_sales_refresh();
    
    return main_container;
}

typedef struct {
    GtkWidget *dialog;
    GtkWidget *product_combo;
    GtkWidget *quantity_entry;
    GtkWidget *client_entry;
    GtkWidget *price_label;
    GtkWidget *total_label;
    Produit *products;
    int product_count;
    int selected_product_index;
} SaleDialog;

static void update_sale_total(SaleDialog *sd) {
    if (sd->selected_product_index < 0 || sd->selected_product_index >= sd->product_count) {
        gtk_label_set_text(GTK_LABEL(sd->total_label), "0 FCFA");
        return;
    }
    
    const char *qty_text = gtk_editable_get_text(GTK_EDITABLE(sd->quantity_entry));
    int quantity = qty_text ? atoi(qty_text) : 1;
    if (quantity <= 0) quantity = 1;
    
    double price = sd->products[sd->selected_product_index].prix_unitaire;
    double total = price * quantity;
    
    char total_text[50];
    snprintf(total_text, sizeof(total_text), "%.0f FCFA", total);
    gtk_label_set_text(GTK_LABEL(sd->total_label), total_text);
}

static void on_product_selected(GtkDropDown *dropdown, GParamSpec *pspec, gpointer user_data) {
    SaleDialog *sd = (SaleDialog *)user_data;
    sd->selected_product_index = gtk_drop_down_get_selected(dropdown);
    
    if (sd->selected_product_index >= 0 && sd->selected_product_index < sd->product_count) {
        char price_text[50];
        snprintf(price_text, sizeof(price_text), "%.0f FCFA", 
                sd->products[sd->selected_product_index].prix_unitaire);
        gtk_label_set_text(GTK_LABEL(sd->price_label), price_text);
        
        update_sale_total(sd);
    }
}

static void on_quantity_changed(GtkEditable *editable, gpointer user_data) {
    SaleDialog *sd = (SaleDialog *)user_data;
    update_sale_total(sd);
}

static void on_save_sale_clicked(GtkButton *button, gpointer user_data) {
    SaleDialog *sd = (SaleDialog *)user_data;
    
    if (sd->selected_product_index < 0 || sd->selected_product_index >= sd->product_count) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur: Veuillez selectionner un produit");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(sd->dialog), NULL, NULL, NULL);
        return;
    }
    
    const char *qty_text = gtk_editable_get_text(GTK_EDITABLE(sd->quantity_entry));
    int quantity = qty_text ? atoi(qty_text) : 0;
    
    if (quantity <= 0) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur: La quantite doit etre superieure a 0");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(sd->dialog), NULL, NULL, NULL);
        return;
    }
    
    Produit *product = &sd->products[sd->selected_product_index];
    
    if (quantity > product->quantite_stock) {
        char error_msg[200];
        snprintf(error_msg, sizeof(error_msg), 
                "Erreur: Stock insuffisant. Disponible: %d unites", product->quantite_stock);
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new(error_msg);
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(sd->dialog), NULL, NULL, NULL);
        return;
    }
    
    // Create sale
    Vente vente;
    vente.id = 0;
    vente.produit_id = product->id;
    strncpy(vente.produit_nom, product->nom, sizeof(vente.produit_nom) - 1);
    vente.produit_nom[sizeof(vente.produit_nom) - 1] = '\0';
    
    vente.quantite = quantity;
    vente.prix_unitaire = product->prix_unitaire;
    vente.total = product->prix_unitaire * quantity;
    vente.vendeur_id = auth_get_user_id();
    
    strncpy(vente.vendeur_nom, auth_get_username(), sizeof(vente.vendeur_nom) - 1);
    vente.vendeur_nom[sizeof(vente.vendeur_nom) - 1] = '\0';
    
    const char *client_text = gtk_editable_get_text(GTK_EDITABLE(sd->client_entry));
    strncpy(vente.client, client_text ? client_text : "", sizeof(vente.client) - 1);
    vente.client[sizeof(vente.client) - 1] = '\0';
    
    // Get current date
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(vente.date, sizeof(vente.date), "%Y-%m-%d %H:%M:%S", t);
    
    // Save sale
    if (db_add_sale(&vente)) {
        ui_sales_refresh();
        
        GtkAlertDialog *success_dialog = gtk_alert_dialog_new("Vente enregistree avec succes!");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(success_dialog, buttons);
        gtk_alert_dialog_choose(success_dialog, NULL, NULL, NULL, NULL);
        
        gtk_window_destroy(GTK_WINDOW(sd->dialog));
        free(sd->products);
        g_free(sd);
    } else {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Erreur lors de l'enregistrement de la vente");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, GTK_WINDOW(sd->dialog), NULL, NULL, NULL);
    }
}

static void show_new_sale_dialog(void) {
    SaleDialog *sd = g_malloc(sizeof(SaleDialog));
    sd->selected_product_index = -1;
    
    // Load products
    sd->products = db_get_all_products(&sd->product_count);
    
    if (sd->product_count == 0 || !sd->products) {
        GtkAlertDialog *error_dialog = gtk_alert_dialog_new("Aucun produit disponible. Ajoutez des produits d'abord.");
        const char *buttons[] = {"OK", NULL};
        gtk_alert_dialog_set_buttons(error_dialog, buttons);
        gtk_alert_dialog_choose(error_dialog, NULL, NULL, NULL, NULL);
        g_free(sd);
        return;
    }
    
    // Create dialog window
    sd->dialog = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(sd->dialog), "Nouvelle Vente");
    gtk_window_set_default_size(GTK_WINDOW(sd->dialog), 500, 500);
    gtk_window_set_modal(GTK_WINDOW(sd->dialog), TRUE);
    
    // Main container
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_window_set_child(GTK_WINDOW(sd->dialog), main_box);
    
    // Form container
    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_margin_start(form_box, 24);
    gtk_widget_set_margin_end(form_box, 24);
    gtk_widget_set_margin_top(form_box, 24);
    gtk_widget_set_margin_bottom(form_box, 24);
    gtk_box_append(GTK_BOX(main_box), form_box);
    
    // Product selection
    GtkWidget *product_label = gtk_label_new("Produit *");
    gtk_widget_set_halign(product_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), product_label);
    
    // Create string list for products
    GtkStringList *string_list = gtk_string_list_new(NULL);
    for (int i = 0; i < sd->product_count; i++) {
        char product_text[200];
        snprintf(product_text, sizeof(product_text), "%s - %s (Stock: %d)", 
                sd->products[i].code, sd->products[i].nom, sd->products[i].quantite_stock);
        gtk_string_list_append(string_list, product_text);
    }
    
    sd->product_combo = gtk_drop_down_new(G_LIST_MODEL(string_list), NULL);
    gtk_widget_add_css_class(sd->product_combo, "form-input");
    g_signal_connect(sd->product_combo, "notify::selected", G_CALLBACK(on_product_selected), sd);
    gtk_box_append(GTK_BOX(form_box), sd->product_combo);
    
    // Price display
    GtkWidget *price_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(form_box), price_box);
    
    GtkWidget *price_title = gtk_label_new("Prix unitaire:");
    gtk_widget_add_css_class(price_title, "text-muted");
    gtk_box_append(GTK_BOX(price_box), price_title);
    
    sd->price_label = gtk_label_new("0 FCFA");
    gtk_widget_add_css_class(sd->price_label, "product-price");
    gtk_box_append(GTK_BOX(price_box), sd->price_label);
    
    // Quantity
    GtkWidget *qty_label = gtk_label_new("Quantite *");
    gtk_widget_set_halign(qty_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), qty_label);
    
    sd->quantity_entry = gtk_entry_new();
    gtk_widget_add_css_class(sd->quantity_entry, "form-input");
    gtk_editable_set_text(GTK_EDITABLE(sd->quantity_entry), "1");
    g_signal_connect(sd->quantity_entry, "changed", G_CALLBACK(on_quantity_changed), sd);
    gtk_box_append(GTK_BOX(form_box), sd->quantity_entry);
    
    // Client
    GtkWidget *client_label = gtk_label_new("Nom du client (optionnel)");
    gtk_widget_set_halign(client_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), client_label);
    
    sd->client_entry = gtk_entry_new();
    gtk_widget_add_css_class(sd->client_entry, "form-input");
    gtk_box_append(GTK_BOX(form_box), sd->client_entry);
    
    // Total display
    GtkWidget *separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_set_margin_top(separator, 8);
    gtk_widget_set_margin_bottom(separator, 8);
    gtk_box_append(GTK_BOX(form_box), separator);
    
    GtkWidget *total_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_box_append(GTK_BOX(form_box), total_box);
    
    GtkWidget *total_title = gtk_label_new("TOTAL:");
    gtk_widget_add_css_class(total_title, "sale-total");
    gtk_widget_set_hexpand(total_title, TRUE);
    gtk_widget_set_halign(total_title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(total_box), total_title);
    
    sd->total_label = gtk_label_new("0 FCFA");
    gtk_widget_add_css_class(sd->total_label, "sale-total");
    gtk_widget_set_halign(sd->total_label, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(total_box), sd->total_label);
    
    // Buttons
    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_halign(button_box, GTK_ALIGN_END);
    gtk_widget_set_margin_top(button_box, 16);
    gtk_box_append(GTK_BOX(form_box), button_box);
    
    GtkWidget *cancel_btn = gtk_button_new_with_label("Annuler");
    gtk_widget_add_css_class(cancel_btn, "btn-secondary");
    g_signal_connect_swapped(cancel_btn, "clicked", G_CALLBACK(gtk_window_destroy), sd->dialog);
    gtk_box_append(GTK_BOX(button_box), cancel_btn);
    
    GtkWidget *save_btn = gtk_button_new_with_label("Enregistrer la Vente");
    gtk_widget_add_css_class(save_btn, "btn-success");
    g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_sale_clicked), sd);
    gtk_box_append(GTK_BOX(button_box), save_btn);
    
    // Show dialog
    gtk_widget_set_visible(sd->dialog, TRUE);
}
