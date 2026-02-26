#include <gtk/gtk.h>
#include "database.h"
#include "auth.h"
#include "ui_login.h"
#include "ui_main.h"
#include "init_data.h"
#include <stdio.h>

// Global application state
static GtkApplication *app = NULL;
static GtkWidget *login_window = NULL;
static MainWindow *main_window = NULL;

static gboolean on_main_window_close(GtkWindow *window, gpointer user_data) {
    // When main window closes, quit the application
    g_application_quit(G_APPLICATION(app));
    return FALSE; // Allow the window to close
}

// Show main window after successful login
static void on_login_success(gpointer user_data) {
    printf("Login successful, showing main window\n");
    
    if (login_window) {
        gtk_widget_set_visible(login_window, FALSE);
    }
    
    // Create and show main window
    if (!main_window) {
        main_window = ui_main_create(app);
        g_signal_connect(main_window->window, "close-request", 
                        G_CALLBACK(on_main_window_close), NULL);
    }
    ui_main_update_for_role(main_window);
    ui_main_show(main_window);
}

void on_logout_complete(void) {
    printf("Logout complete, showing login window\n");
    
    // Hide and destroy main window
    if (main_window) {
        gtk_widget_set_visible(main_window->window, FALSE);
        gtk_window_destroy(GTK_WINDOW(main_window->window));
        ui_main_destroy(main_window);
        main_window = NULL;
    }
    
    // Show login window again
    if (login_window) {
        // Clear the password field
        gtk_widget_set_visible(login_window, TRUE);
        gtk_window_present(GTK_WINDOW(login_window));
    }
}

static gboolean on_login_window_close(GtkWindow *window, gpointer user_data) {
    // When login window closes, quit the application
    g_application_quit(G_APPLICATION(app));
    return FALSE; // Allow the window to close
}

// Application activation
static void on_activate(GtkApplication *application, gpointer user_data) {
    app = application;
    
    // Load CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(css_provider, "src/style.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css_provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );
    
    // Create login window
    login_window = ui_login_create_window(application);
    ui_login_set_callback(on_login_success, NULL);
    
    g_signal_connect(login_window, "close-request", 
                    G_CALLBACK(on_login_window_close), NULL);
    
    ui_login_show(login_window);
}

int main(int argc, char *argv[]) {
    // Initialize database
    if (!db_init("gestionstock.db")) {
        fprintf(stderr, "Erreur: Impossible d'initialiser la base de donnees\n");
        return 1;
    }
    
    printf("Base de donnees initialisee avec succes\n");
    
    // Initialize sample data
    init_sample_data();
    
    // Create GTK application
    GtkApplication *application = gtk_application_new(
        "com.gestionstock.app",
        G_APPLICATION_DEFAULT_FLAGS
    );
    
    g_signal_connect(application, "activate", G_CALLBACK(on_activate), NULL);
    
    int status = g_application_run(G_APPLICATION(application), argc, argv);
    
    // Cleanup
    g_object_unref(application);
    db_close();
    
    return status;
}
