#include "ui_login.h"
#include "auth.h"
#include <string.h>

// Callback storage
static LoginCallback login_success_callback = NULL;
static gpointer login_callback_data = NULL;

void ui_login_set_callback(LoginCallback callback, gpointer user_data) {
    login_success_callback = callback;
    login_callback_data = user_data;
}

// Login button clicked
static void on_login_clicked(GtkButton *button, gpointer user_data) {
    GtkWidget **widgets = (GtkWidget **)user_data;
    GtkEntry *password_entry = GTK_ENTRY(widgets[0]);
    GtkLabel *error_label = GTK_LABEL(widgets[1]);
    GtkWindow *window = GTK_WINDOW(widgets[2]);
    
    const char *password = gtk_editable_get_text(GTK_EDITABLE(password_entry));
    
    if (auth_login(password)) {
        // Clear error message
        gtk_label_set_text(error_label, "");
        
        gtk_editable_set_text(GTK_EDITABLE(password_entry), "");
        
        // Call success callback (window will be hidden in main.c)
        if (login_success_callback) {
            login_success_callback(login_callback_data);
        }
    } else {
        // Show error message
        gtk_label_set_markup(error_label, 
            "<span foreground='#dc2626' weight='bold'>Mot de passe incorrect</span>");
        
        // Clear password field
        gtk_editable_set_text(GTK_EDITABLE(password_entry), "");
    }
}

// Enter key pressed in password field
static void on_password_activate(GtkEntry *entry, gpointer user_data) {
    GtkButton *login_button = GTK_BUTTON(user_data);
    g_signal_emit_by_name(login_button, "clicked");
}

GtkWidget* ui_login_create_window(GtkApplication *app) {
    // Create window
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GestionStock - Connexion");
    gtk_window_set_default_size(GTK_WINDOW(window), 450, 550);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    
    // Main container
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(main_box, "login-container");
    gtk_window_set_child(GTK_WINDOW(window), main_box);
    
    // Header section
    GtkWidget *header_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(header_box, "login-header");
    gtk_widget_set_margin_top(header_box, 60);
    gtk_widget_set_margin_bottom(header_box, 40);
    gtk_box_append(GTK_BOX(main_box), header_box);
    
    // App icon/logo
    GtkWidget *icon_label = gtk_label_new("📦");
    gtk_widget_add_css_class(icon_label, "login-icon");
    gtk_box_append(GTK_BOX(header_box), icon_label);
    
    // Title
    GtkWidget *title = gtk_label_new("GestionStock");
    gtk_widget_add_css_class(title, "login-title");
    gtk_box_append(GTK_BOX(header_box), title);
    
    // Subtitle
    GtkWidget *subtitle = gtk_label_new("Système de Gestion de Stock");
    gtk_widget_add_css_class(subtitle, "login-subtitle");
    gtk_box_append(GTK_BOX(header_box), subtitle);
    
    // Form container
    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_widget_add_css_class(form_box, "login-form");
    gtk_widget_set_margin_start(form_box, 50);
    gtk_widget_set_margin_end(form_box, 50);
    gtk_box_append(GTK_BOX(main_box), form_box);
    
    // Password label
    GtkWidget *password_label = gtk_label_new("Mot de passe");
    gtk_widget_add_css_class(password_label, "form-label");
    gtk_widget_set_halign(password_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(form_box), password_label);
    
    // Password entry
    GtkWidget *password_entry = gtk_password_entry_new();
    gtk_widget_add_css_class(password_entry, "form-input");
    gtk_password_entry_set_show_peek_icon(GTK_PASSWORD_ENTRY(password_entry), TRUE);
    gtk_box_append(GTK_BOX(form_box), password_entry);
    
    // Error label
    GtkWidget *error_label = gtk_label_new("");
    gtk_widget_add_css_class(error_label, "error-message");
    gtk_widget_set_margin_top(error_label, 8);
    gtk_box_append(GTK_BOX(form_box), error_label);
    
    // Login button
    GtkWidget *login_button = gtk_button_new_with_label("Se connecter");
    gtk_widget_add_css_class(login_button, "login-button");
    gtk_widget_set_margin_top(login_button, 12);
    gtk_box_append(GTK_BOX(form_box), login_button);
    
    // Info section
    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(info_box, "login-info");
    gtk_widget_set_margin_top(info_box, 40);
    gtk_widget_set_margin_start(info_box, 50);
    gtk_widget_set_margin_end(info_box, 50);
    gtk_box_append(GTK_BOX(main_box), info_box);
    
    GtkWidget *info_title = gtk_label_new("Accès:");
    gtk_widget_add_css_class(info_title, "info-title");
    gtk_widget_set_halign(info_title, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(info_box), info_title);
    
    GtkWidget *info_employee = gtk_label_new("• Employé: azerty");
    gtk_widget_add_css_class(info_employee, "info-text");
    gtk_widget_set_halign(info_employee, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(info_box), info_employee);
    
    GtkWidget *info_admin = gtk_label_new("• Administrateur: querty");
    gtk_widget_add_css_class(info_admin, "info-text");
    gtk_widget_set_halign(info_admin, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(info_box), info_admin);
    
    // Store widgets for callbacks
    static GtkWidget *callback_widgets[3];
    callback_widgets[0] = password_entry;
    callback_widgets[1] = error_label;
    callback_widgets[2] = window;
    
    // Connect signals
    g_signal_connect(login_button, "clicked", G_CALLBACK(on_login_clicked), callback_widgets);
    g_signal_connect(password_entry, "activate", G_CALLBACK(on_password_activate), login_button);
    
    return window;
}

void ui_login_show(GtkWidget *window) {
    gtk_widget_set_visible(window, TRUE);
}
