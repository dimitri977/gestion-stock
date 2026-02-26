#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <gtk/gtk.h>

// Login window
GtkWidget* ui_login_create_window(GtkApplication *app);
void ui_login_show(GtkWidget *window);

// Callback for successful login
typedef void (*LoginCallback)(gpointer user_data);
void ui_login_set_callback(LoginCallback callback, gpointer user_data);

#endif // UI_LOGIN_H
