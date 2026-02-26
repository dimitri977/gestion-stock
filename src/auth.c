#include "auth.h"
#include <string.h>
#include <stdio.h>

// Passwords
#define EMPLOYEE_PASSWORD "azerty"
#define ADMIN_PASSWORD "querty"

// Global session
Session current_session = {
    .is_authenticated = false,
    .role = ROLE_NONE,
    .username = "",
    .user_id = 0
};

bool auth_login(const char *password) {
    if (password == NULL || strlen(password) == 0) {
        return false;
    }
    
    // Check admin password
    if (strcmp(password, ADMIN_PASSWORD) == 0) {
        current_session.is_authenticated = true;
        current_session.role = ROLE_ADMIN;
        current_session.user_id = 1;
        strcpy(current_session.username, "Administrateur");
        printf("Connexion réussie: Administrateur\n");
        return true;
    }
    
    // Check employee password
    if (strcmp(password, EMPLOYEE_PASSWORD) == 0) {
        current_session.is_authenticated = true;
        current_session.role = ROLE_EMPLOYEE;
        current_session.user_id = 2;
        strcpy(current_session.username, "Employé");
        printf("Connexion réussie: Employé\n");
        return true;
    }
    
    printf("Mot de passe incorrect\n");
    return false;
}

void auth_logout(void) {
    current_session.is_authenticated = false;
    current_session.role = ROLE_NONE;
    current_session.user_id = 0;
    memset(current_session.username, 0, sizeof(current_session.username));
    printf("Déconnexion réussie\n");
}

bool auth_is_authenticated(void) {
    return current_session.is_authenticated;
}

bool auth_has_role(UserRole required_role) {
    if (!current_session.is_authenticated) {
        return false;
    }
    
    // Admin has access to everything
    if (current_session.role == ROLE_ADMIN) {
        return true;
    }
    
    // Check specific role
    return current_session.role >= required_role;
}

UserRole auth_get_role(void) {
    return current_session.role;
}

const char* auth_get_username(void) {
    return current_session.username;
}

int auth_get_user_id(void) {
    return current_session.user_id;
}
