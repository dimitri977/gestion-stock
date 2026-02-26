#ifndef UI_MAIN_H
#define UI_MAIN_H

#include <gtk/gtk.h>

// Main application window
typedef struct {
    GtkWidget *window;
    GtkWidget *header_bar;
    GtkWidget *sidebar;
    GtkWidget *content_stack;
    GtkWidget *user_label;
    
    // Navigation buttons
    GtkWidget *nav_dashboard;
    GtkWidget *nav_products;
    GtkWidget *nav_sales;
    GtkWidget *nav_reports;
    
    // Content pages
    GtkWidget *page_dashboard;
    GtkWidget *page_products;
    GtkWidget *page_sales;
    GtkWidget *page_reports;
} MainWindow;

// Create and show main window
MainWindow* ui_main_create(GtkApplication *app);
void ui_main_show(MainWindow *main_win);
void ui_main_destroy(MainWindow *main_win);
void ui_main_update_for_role(MainWindow *main_win);

#endif // UI_MAIN_H
