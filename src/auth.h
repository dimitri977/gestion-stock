#ifndef AUTH_H
#define AUTH_H

#include <stdbool.h>

// User roles
typedef enum {
    ROLE_NONE = 0,
    ROLE_EMPLOYEE = 1,  // Can view products and sales
    ROLE_ADMIN = 2      // Can manage everything
} UserRole;

// Current session
typedef struct {
    bool is_authenticated;
    UserRole role;
    char username[50];
    int user_id;
} Session;

// Global session
extern Session current_session;

// Authentication functions
bool auth_login(const char *password);
void auth_logout(void);
bool auth_is_authenticated(void);
bool auth_has_role(UserRole required_role);
UserRole auth_get_role(void);
const char* auth_get_username(void);
int auth_get_user_id(void);

#endif // AUTH_H
