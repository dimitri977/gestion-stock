#include "ui_main.h"
#include "auth.h"
#include "database.h"
#include <time.h>
#include "ui_products.h"
#include "ui_sales.h"
#include "ui_reports.h"  // Added include

// Navigation button clicked
static void on_nav_clicked(GtkButton *button, gpointer user_data) {
    MainWindow *main_win = (MainWindow *)user_data;
    const char *page_name = (const char *)g_object_get_data(G_OBJECT(button), "page-name");
    
    if (page_name) {
        gtk_stack_set_visible_child_name(GTK_STACK(main_win->content_stack), page_name);
        
        // Update active state for all nav buttons
        gtk_widget_remove_css_class(main_win->nav_dashboard, "active");
        gtk_widget_remove_css_class(main_win->nav_products, "active");
        gtk_widget_remove_css_class(main_win->nav_sales, "active");
        if (main_win->nav_reports) {
            gtk_widget_remove_css_class(main_win->nav_reports, "active");
        }
        
        gtk_widget_add_css_class(GTK_WIDGET(button), "active");
    }
}

static void on_logout_response(GObject *source, GAsyncResult *result, gpointer user_data) {
    MainWindow *main_win = (MainWindow *)user_data;
    GtkAlertDialog *dialog = GTK_ALERT_DIALOG(source);
    
    int response = gtk_alert_dialog_choose_finish(dialog, result, NULL);
    
    // Response 0 = Yes, 1 = No
    if (response == 0) {
        auth_logout();
        
        extern void on_logout_complete(void);
        on_logout_complete();
    }
}

// Logout button clicked
static void on_logout_clicked(GtkButton *button, gpointer user_data) {
    MainWindow *main_win = (MainWindow *)user_data;
    
    GtkAlertDialog *dialog = gtk_alert_dialog_new("Voulez-vous vraiment vous déconnecter?");
    
    const char *buttons[] = {"Oui", "Non", NULL};
    gtk_alert_dialog_set_buttons(dialog, buttons);
    gtk_alert_dialog_set_default_button(dialog, 1); // Default to "Non"
    gtk_alert_dialog_set_cancel_button(dialog, 1);  // Cancel = "Non"
    
    gtk_alert_dialog_choose(dialog, 
                           GTK_WINDOW(main_win->window),
                           NULL,
                           on_logout_response,
                           main_win);
}

static GtkWidget* create_dashboard_page(MainWindow *main_win) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);
    gtk_widget_set_margin_top(box, 24);
    gtk_widget_set_margin_bottom(box, 24);
    
    // Welcome card
    GtkWidget *welcome_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(welcome_card, "card");
    gtk_box_append(GTK_BOX(box), welcome_card);
    
    GtkWidget *welcome_title = gtk_label_new(NULL);
    char welcome_text[200];
    snprintf(welcome_text, sizeof(welcome_text), 
             "Bienvenue, %s", auth_get_username());
    gtk_label_set_markup(GTK_LABEL(welcome_title), 
                        g_strdup_printf("<span size='x-large' weight='bold'>%s</span>", welcome_text));
    gtk_widget_set_halign(welcome_title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(welcome_card), welcome_title);
    
    GtkWidget *welcome_subtitle = gtk_label_new("Tableau de bord - GestionStock");
    gtk_widget_add_css_class(welcome_subtitle, "text-muted");
    gtk_widget_set_halign(welcome_subtitle, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(welcome_card), welcome_subtitle);
    
    // Stats grid with real data
    GtkWidget *stats_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(stats_grid), 16);
    gtk_grid_set_column_spacing(GTK_GRID(stats_grid), 16);
    gtk_box_append(GTK_BOX(box), stats_grid);
    
    // Get real statistics
    int product_count = 0;
    Produit *products = db_get_all_products(&product_count);
    
    int sales_count = 0;
    Vente *sales = db_get_all_sales(&sales_count);
    
    // Calculate statistics
    int low_stock_count = 0;
    double total_value = 0.0;
    double today_sales = 0.0;
    
    // Get today's date
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char today[20];
    strftime(today, sizeof(today), "%Y-%m-%d", t);
    
    if (products) {
        for (int i = 0; i < product_count; i++) {
            total_value += products[i].prix_unitaire * products[i].quantite_stock;
            if (products[i].quantite_stock < 20) {
                low_stock_count++;
            }
        }
        free(products);
    }
    
    if (sales) {
        for (int i = 0; i < sales_count; i++) {
            if (strncmp(sales[i].date, today, 10) == 0) {
                today_sales += sales[i].total;
            }
        }
        free(sales);
    }
    
    // Stat cards with real data
    char stat_values[4][50];
    snprintf(stat_values[0], sizeof(stat_values[0]), "%d", product_count);
    snprintf(stat_values[1], sizeof(stat_values[1]), "%.0f FCFA", today_sales);
    snprintf(stat_values[2], sizeof(stat_values[2]), "%.0f FCFA", total_value);
    snprintf(stat_values[3], sizeof(stat_values[3]), "%d", low_stock_count);
    
    const char *stat_titles[] = {"Produits en Stock", "Ventes du Jour", "Valeur Totale", "Alertes Stock"};
    const char *stat_colors[] = {"#3b82f6", "#10b981", "#f59e0b", "#ef4444"};
    
    for (int i = 0; i < 4; i++) {
        GtkWidget *stat_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
        gtk_widget_add_css_class(stat_card, "card");
        gtk_widget_set_hexpand(stat_card, TRUE);
        
        GtkWidget *stat_title = gtk_label_new(stat_titles[i]);
        gtk_widget_add_css_class(stat_title, "text-muted");
        gtk_widget_set_halign(stat_title, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(stat_card), stat_title);
        
        GtkWidget *stat_value = gtk_label_new(NULL);
        gtk_label_set_markup(GTK_LABEL(stat_value),
                           g_strdup_printf("<span size='xx-large' weight='bold' foreground='%s'>%s</span>",
                                         stat_colors[i], stat_values[i]));
        gtk_widget_set_halign(stat_value, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(stat_card), stat_value);
        
        gtk_grid_attach(GTK_GRID(stats_grid), stat_card, i % 2, i / 2, 1, 1);
    }
    
    // Quick actions
    GtkWidget *actions_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_add_css_class(actions_card, "card");
    gtk_box_append(GTK_BOX(box), actions_card);
    
    GtkWidget *actions_title = gtk_label_new("Actions Rapides");
    gtk_widget_add_css_class(actions_title, "card-title");
    gtk_widget_set_halign(actions_title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(actions_card), actions_title);
    
    GtkWidget *actions_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_box_append(GTK_BOX(actions_card), actions_box);
    
    if (auth_has_role(ROLE_ADMIN)) {
        GtkWidget *btn_add_product = gtk_button_new_with_label("Ajouter un Produit");
        gtk_widget_add_css_class(btn_add_product, "btn-primary");
        g_signal_connect(btn_add_product, "clicked", 
                        G_CALLBACK(on_nav_clicked), 
                        main_win);
        g_object_set_data(G_OBJECT(btn_add_product), "page-name", "products");
        gtk_box_append(GTK_BOX(actions_box), btn_add_product);
        
        GtkWidget *btn_new_sale = gtk_button_new_with_label("Nouvelle Vente");
        gtk_widget_add_css_class(btn_new_sale, "btn-success");
        g_signal_connect(btn_new_sale, "clicked", 
                        G_CALLBACK(on_nav_clicked), 
                        main_win);
        g_object_set_data(G_OBJECT(btn_new_sale), "page-name", "sales");
        gtk_box_append(GTK_BOX(actions_box), btn_new_sale);
    }
    
    GtkWidget *btn_view_products = gtk_button_new_with_label("Voir les Produits");
    gtk_widget_add_css_class(btn_view_products, "btn-secondary");
    g_signal_connect(btn_view_products, "clicked", 
                    G_CALLBACK(on_nav_clicked), 
                    main_win);
    g_object_set_data(G_OBJECT(btn_view_products), "page-name", "products");
    gtk_box_append(GTK_BOX(actions_box), btn_view_products);
    
    return box;
}

// Create placeholder page
static GtkWidget* create_placeholder_page(const char *title, const char *description) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_valign(box, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
    
    GtkWidget *icon = gtk_label_new("📦");
    gtk_label_set_markup(GTK_LABEL(icon), 
                        "<span size='72000'>📦</span>");
    gtk_box_append(GTK_BOX(box), icon);
    
    GtkWidget *title_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(title_label),
                        g_strdup_printf("<span size='x-large' weight='bold'>%s</span>", title));
    gtk_box_append(GTK_BOX(box), title_label);
    
    GtkWidget *desc_label = gtk_label_new(description);
    gtk_widget_add_css_class(desc_label, "text-muted");
    gtk_box_append(GTK_BOX(box), desc_label);
    
    return box;
}

MainWindow* ui_main_create(GtkApplication *app) {
    MainWindow *main_win = g_malloc(sizeof(MainWindow));
    
    // Create main window
    main_win->window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(main_win->window), "GestionStock");
    gtk_window_set_default_size(GTK_WINDOW(main_win->window), 1200, 800);
    gtk_widget_add_css_class(main_win->window, "main-window");
    
    // Main container
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_window_set_child(GTK_WINDOW(main_win->window), main_box);
    
    // Header bar
    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(header, "header-bar");
    gtk_widget_set_hexpand(header, TRUE);
    gtk_box_append(GTK_BOX(main_box), header);
    
    // Header left side
    GtkWidget *header_left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_widget_set_margin_start(header_left, 24);
    gtk_widget_set_margin_top(header_left, 12);
    gtk_widget_set_margin_bottom(header_left, 12);
    gtk_box_append(GTK_BOX(header), header_left);
    
    GtkWidget *app_title = gtk_label_new("GestionStock");
    gtk_widget_add_css_class(app_title, "header-title");
    gtk_widget_set_halign(app_title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(header_left), app_title);
    
    GtkWidget *app_subtitle = gtk_label_new("Système de Gestion de Stock");
    gtk_widget_add_css_class(app_subtitle, "header-subtitle");
    gtk_widget_set_halign(app_subtitle, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(header_left), app_subtitle);
    
    // Spacer
    GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_hexpand(spacer, TRUE);
    gtk_box_append(GTK_BOX(header), spacer);
    
    // Header right side
    GtkWidget *header_right = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_margin_end(header_right, 24);
    gtk_box_append(GTK_BOX(header), header_right);
    
    // User badge
    main_win->user_label = gtk_label_new(auth_get_username());
    gtk_widget_add_css_class(main_win->user_label, "user-badge");
    gtk_box_append(GTK_BOX(header_right), main_win->user_label);
    
    // Logout button
    GtkWidget *logout_btn = gtk_button_new_with_label("Déconnexion");
    gtk_widget_add_css_class(logout_btn, "btn-secondary");
    g_signal_connect(logout_btn, "clicked", G_CALLBACK(on_logout_clicked), main_win);
    gtk_box_append(GTK_BOX(header_right), logout_btn);
    
    // Content area with sidebar
    GtkWidget *content_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_vexpand(content_box, TRUE);
    gtk_box_append(GTK_BOX(main_box), content_box);
    
    // Sidebar
    main_win->sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(main_win->sidebar, "sidebar");
    gtk_widget_set_size_request(main_win->sidebar, 240, -1);
    gtk_widget_set_margin_top(main_win->sidebar, 16);
    gtk_widget_set_margin_bottom(main_win->sidebar, 16);
    gtk_box_append(GTK_BOX(content_box), main_win->sidebar);
    
    // Navigation buttons
    main_win->nav_dashboard = gtk_button_new_with_label("📊 Tableau de Bord");
    gtk_widget_add_css_class(main_win->nav_dashboard, "nav-button");
    gtk_widget_add_css_class(main_win->nav_dashboard, "active");
    g_object_set_data(G_OBJECT(main_win->nav_dashboard), "page-name", "dashboard");
    g_signal_connect(main_win->nav_dashboard, "clicked", G_CALLBACK(on_nav_clicked), main_win);
    gtk_box_append(GTK_BOX(main_win->sidebar), main_win->nav_dashboard);
    
    main_win->nav_products = gtk_button_new_with_label("📦 Produits");
    gtk_widget_add_css_class(main_win->nav_products, "nav-button");
    g_object_set_data(G_OBJECT(main_win->nav_products), "page-name", "products");
    g_signal_connect(main_win->nav_products, "clicked", G_CALLBACK(on_nav_clicked), main_win);
    gtk_box_append(GTK_BOX(main_win->sidebar), main_win->nav_products);
    
    main_win->nav_sales = gtk_button_new_with_label("💰 Ventes");
    gtk_widget_add_css_class(main_win->nav_sales, "nav-button");
    g_object_set_data(G_OBJECT(main_win->nav_sales), "page-name", "sales");
    g_signal_connect(main_win->nav_sales, "clicked", G_CALLBACK(on_nav_clicked), main_win);
    gtk_box_append(GTK_BOX(main_win->sidebar), main_win->nav_sales);
    
    // Reports only for admin
    if (auth_has_role(ROLE_ADMIN)) {
        main_win->nav_reports = gtk_button_new_with_label("📈 Rapports");
        gtk_widget_add_css_class(main_win->nav_reports, "nav-button");
        g_object_set_data(G_OBJECT(main_win->nav_reports), "page-name", "reports");
        g_signal_connect(main_win->nav_reports, "clicked", G_CALLBACK(on_nav_clicked), main_win);
        gtk_box_append(GTK_BOX(main_win->sidebar), main_win->nav_reports);
    } else {
        main_win->nav_reports = NULL;
    }
    
    // Content stack
    main_win->content_stack = gtk_stack_new();
    gtk_widget_add_css_class(main_win->content_stack, "content-area");
    gtk_widget_set_hexpand(main_win->content_stack, TRUE);
    gtk_widget_set_vexpand(main_win->content_stack, TRUE);
    gtk_box_append(GTK_BOX(content_box), main_win->content_stack);
    
    // Create pages
    main_win->page_dashboard = create_dashboard_page(main_win);
    gtk_stack_add_named(GTK_STACK(main_win->content_stack), main_win->page_dashboard, "dashboard");
    
    main_win->page_products = ui_products_create_page();
    gtk_stack_add_named(GTK_STACK(main_win->content_stack), main_win->page_products, "products");
    
    main_win->page_sales = ui_sales_create_page();
    gtk_stack_add_named(GTK_STACK(main_win->content_stack), main_win->page_sales, "sales");
    
    if (auth_has_role(ROLE_ADMIN)) {
        main_win->page_reports = ui_reports_create_page();
        gtk_stack_add_named(GTK_STACK(main_win->content_stack), main_win->page_reports, "reports");
    }
    
    return main_win;
}

void ui_main_show(MainWindow *main_win) {
    if (main_win && main_win->window) {
        gtk_widget_set_visible(main_win->window, TRUE);
    }
}

void ui_main_destroy(MainWindow *main_win) {
    if (main_win) {
        g_free(main_win);
    }
}

void ui_main_update_for_role(MainWindow *main_win) {
    if (main_win && main_win->user_label) {
        gtk_label_set_text(GTK_LABEL(main_win->user_label), auth_get_username());
    }
}
