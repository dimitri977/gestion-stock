#include "ui_reports.h"
#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static GtkWidget *main_container = NULL;
static GtkWidget *month_combo = NULL;
static GtkWidget *year_entry = NULL;
static GtkWidget *report_content = NULL;

static void update_report(void) {
    if (!report_content) return;
    
    // Clear content
    GtkWidget *child = gtk_widget_get_first_child(report_content);
    while (child) {
        GtkWidget *next = gtk_widget_get_next_sibling(child);
        gtk_box_remove(GTK_BOX(report_content), child);
        child = next;
    }
    
    // Get selected month/year
    int month = gtk_drop_down_get_selected(GTK_DROP_DOWN(month_combo)) + 1;
    const char *year_str = gtk_editable_get_text(GTK_EDITABLE(year_entry));
    int year = year_str ? atoi(year_str) : 2024;
    
    // Get sales data
    int count = 0;
    Vente *ventes = db_get_all_sales(&count);
    
    double total_sales = 0.0;
    int sales_count = 0;
    int products_sold = 0;
    
    // Filter sales by month/year
    if (ventes) {
        for (int i = 0; i < count; i++) {
            int y, m, d;
            sscanf(ventes[i].date, "%d-%d-%d", &y, &m, &d);
            
            if (y == year && m == month) {
                total_sales += ventes[i].total;
                sales_count++;
                products_sold += ventes[i].quantite;
            }
        }
    }
    
    // Summary cards
    GtkWidget *summary_grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(summary_grid), 16);
    gtk_grid_set_column_spacing(GTK_GRID(summary_grid), 16);
    gtk_box_append(GTK_BOX(report_content), summary_grid);
    
    const char *titles[] = {"Chiffre d'Affaires", "Nombre de Ventes", "Produits Vendus"};
    char values[3][50];
    snprintf(values[0], sizeof(values[0]), "%.0f FCFA", total_sales);
    snprintf(values[1], sizeof(values[1]), "%d", sales_count);
    snprintf(values[2], sizeof(values[2]), "%d", products_sold);
    const char *colors[] = {"#10b981", "#3b82f6", "#f59e0b"};
    
    for (int i = 0; i < 3; i++) {
        GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
        gtk_widget_add_css_class(card, "card");
        gtk_widget_set_hexpand(card, TRUE);
        
        GtkWidget *title = gtk_label_new(titles[i]);
        gtk_widget_add_css_class(title, "text-muted");
        gtk_widget_set_halign(title, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(card), title);
        
        GtkWidget *value = gtk_label_new(NULL);
        gtk_label_set_markup(GTK_LABEL(value),
                           g_strdup_printf("<span size='xx-large' weight='bold' foreground='%s'>%s</span>",
                                         colors[i], values[i]));
        gtk_widget_set_halign(value, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(card), value);
        
        gtk_grid_attach(GTK_GRID(summary_grid), card, i, 0, 1, 1);
    }
    
    // Detailed list if sales exist
    if (sales_count > 0) {
        GtkWidget *list_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
        gtk_widget_add_css_class(list_card, "card");
        gtk_widget_set_margin_top(list_card, 24);
        gtk_box_append(GTK_BOX(report_content), list_card);
        
        GtkWidget *list_title = gtk_label_new("Détail des Ventes");
        gtk_widget_add_css_class(list_title, "card-title");
        gtk_widget_set_halign(list_title, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(list_card), list_title);
        
        // Headers
        GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
        gtk_widget_add_css_class(header, "table-header");
        
        GtkWidget *h1 = gtk_label_new("Date");
        gtk_widget_set_size_request(h1, 120, -1);
        gtk_box_append(GTK_BOX(header), h1);
        
        GtkWidget *h2 = gtk_label_new("Produit");
        gtk_widget_set_hexpand(h2, TRUE);
        gtk_widget_set_halign(h2, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(header), h2);
        
        GtkWidget *h3 = gtk_label_new("Total");
        gtk_widget_set_size_request(h3, 100, -1);
        gtk_widget_set_halign(h3, GTK_ALIGN_END);
        gtk_box_append(GTK_BOX(header), h3);
        
        gtk_box_append(GTK_BOX(list_card), header);
        
        // Rows
        for (int i = 0; i < count; i++) {
            int y, m, d;
            sscanf(ventes[i].date, "%d-%d-%d", &y, &m, &d);
            
            if (y == year && m == month) {
                GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
                gtk_widget_set_margin_top(row, 8);
                gtk_widget_set_margin_bottom(row, 8);
                
                GtkWidget *l1 = gtk_label_new(ventes[i].date);
                gtk_widget_set_size_request(l1, 120, -1);
                gtk_box_append(GTK_BOX(row), l1);
                
                GtkWidget *l2 = gtk_label_new(ventes[i].produit_nom);
                gtk_widget_set_hexpand(l2, TRUE);
                gtk_widget_set_halign(l2, GTK_ALIGN_START);
                gtk_box_append(GTK_BOX(row), l2);
                
                char total_str[50];
                snprintf(total_str, sizeof(total_str), "%.0f FCFA", ventes[i].total);
                GtkWidget *l3 = gtk_label_new(total_str);
                gtk_widget_set_size_request(l3, 100, -1);
                gtk_widget_set_halign(l3, GTK_ALIGN_END);
                gtk_box_append(GTK_BOX(row), l3);
                
                gtk_box_append(GTK_BOX(list_card), row);
                gtk_box_append(GTK_BOX(list_card), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL));
            }
        }
    } else {
        GtkWidget *empty = gtk_label_new("Aucune vente pour cette période");
        gtk_widget_add_css_class(empty, "text-muted");
        gtk_widget_set_margin_top(empty, 32);
        gtk_box_append(GTK_BOX(report_content), empty);
    }
    
    free(ventes);
}

static void on_filter_changed(GObject *object, gpointer user_data) {
    update_report();
}

GtkWidget* ui_reports_create_page(void) {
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
    
    GtkWidget *title = gtk_label_new("Rapports Mensuels");
    gtk_widget_add_css_class(title, "page-title");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(title_box), title);
    
    gtk_box_append(GTK_BOX(toolbar), title_box);
    
    // Filters
    GtkWidget *filter_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(toolbar), filter_box);
    
    // Month selector
    const char *months[] = {
        "Janvier", "Février", "Mars", "Avril", "Mai", "Juin",
        "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre", NULL
    };
    month_combo = gtk_drop_down_new_from_strings(months);
    
    // Set current month
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    gtk_drop_down_set_selected(GTK_DROP_DOWN(month_combo), t->tm_mon);
    
    g_signal_connect(month_combo, "notify::selected", G_CALLBACK(on_filter_changed), NULL);
    gtk_box_append(GTK_BOX(filter_box), month_combo);
    
    // Year entry
    year_entry = gtk_entry_new();
    gtk_widget_set_size_request(year_entry, 80, -1);
    char year_str[10];
    snprintf(year_str, sizeof(year_str), "%d", t->tm_year + 1900);
    gtk_editable_set_text(GTK_EDITABLE(year_entry), year_str);
    g_signal_connect(year_entry, "changed", G_CALLBACK(on_filter_changed), NULL);
    gtk_box_append(GTK_BOX(filter_box), year_entry);
    
    // Content scroll area
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_box_append(GTK_BOX(main_container), scroll);
    
    report_content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_margin_start(report_content, 24);
    gtk_widget_set_margin_end(report_content, 24);
    gtk_widget_set_margin_bottom(report_content, 24);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), report_content);
    
    // Initial load
    update_report();
    
    return main_container;
}

void ui_reports_refresh(void) {
    update_report();
}
