#!/bin/bash
# Script de compilation pour GestionStock GTK4
# Optimisé pour MSYS2 MinGW64
# ==========================================

set -e  # Arrêter en cas d'erreur

# Couleurs
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Fonction pour afficher les messages
print_header() {
    echo -e "${BLUE}========================================${NC}"
    echo -e "${BLUE}  $1${NC}"
    echo -e "${BLUE}========================================${NC}"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_error() {
    echo -e "${RED}✗ $1${NC}"
}

print_info() {
    echo -e "${YELLOW}→ $1${NC}"
}

# Vérifier l'environnement MSYS2
check_environment() {
    print_header "Vérification de l'environnement"
    
    # Vérifier si nous sommes dans MSYS2
    if [[ ! "$MSYSTEM" =~ ^MINGW ]]; then
        print_error "Ce script doit être exécuté dans MSYS2 MinGW 64-bit"
        print_info "Lancez 'MSYS2 MinGW 64-bit' depuis le menu Démarrer"
        exit 1
    fi
    print_success "Environnement MSYS2 détecté: $MSYSTEM"
    
    # Vérifier GCC
    if ! command -v gcc &> /dev/null; then
        print_error "GCC non trouvé!"
        print_info "Installez-le avec: pacman -S mingw-w64-x86_64-gcc"
        exit 1
    fi
    print_success "GCC trouvé: $(gcc --version | head -n1)"
    
    # Vérifier Make
    if ! command -v make &> /dev/null; then
        print_error "Make non trouvé!"
        print_info "Installez-le avec: pacman -S make"
        exit 1
    fi
    print_success "Make trouvé: $(make --version | head -n1)"
    
    # Vérifier pkg-config
    if ! command -v pkg-config &> /dev/null; then
        print_error "pkg-config non trouvé!"
        print_info "Installez-le avec: pacman -S mingw-w64-x86_64-pkg-config"
        exit 1
    fi
    print_success "pkg-config trouvé"
    
    echo ""
}

# Vérifier les dépendances
check_dependencies() {
    print_header "Vérification des dépendances"
    
    local missing_deps=()
    
    # Vérifier GTK4
    if ! pkg-config --exists gtk4; then
        missing_deps+=("mingw-w64-x86_64-gtk4")
    else
        print_success "GTK4 $(pkg-config --modversion gtk4)"
    fi
    
    # Vérifier SQLite3
    if ! pkg-config --exists sqlite3; then
        missing_deps+=("mingw-w64-x86_64-sqlite3")
    else
        print_success "SQLite3 $(pkg-config --modversion sqlite3)"
    fi
    
    # Vérifier Cairo
    if ! pkg-config --exists cairo; then
        missing_deps+=("mingw-w64-x86_64-cairo")
    else
        print_success "Cairo $(pkg-config --modversion cairo)"
    fi
    
    # Vérifier Cairo-PDF
    if ! pkg-config --exists cairo-pdf; then
        missing_deps+=("mingw-w64-x86_64-cairo")
    else
        print_success "Cairo-PDF disponible"
    fi
    
    # Si des dépendances manquent
    if [ ${#missing_deps[@]} -gt 0 ]; then
        echo ""
        print_error "Dépendances manquantes détectées!"
        print_info "Voulez-vous les installer maintenant? (o/n)"
        read -r response
        if [[ "$response" =~ ^[Oo]$ ]]; then
            print_info "Installation des dépendances..."
            pacman -S --needed --noconfirm "${missing_deps[@]}"
            print_success "Dépendances installées"
        else
            print_error "Installation annulée. Installez manuellement avec:"
            echo "  pacman -S ${missing_deps[*]}"
            exit 1
        fi
    fi
    
    echo ""
}

# Nettoyer les anciens fichiers
clean_build() {
    print_header "Nettoyage"
    
    if [ -d "obj" ] || [ -d "bin" ]; then
        print_info "Suppression des anciens fichiers..."
        make clean 2>/dev/null || true
        print_success "Nettoyage terminé"
    else
        print_info "Aucun fichier à nettoyer"
    fi
    
    echo ""
}

# Compiler l'application
compile_app() {
    print_header "Compilation"
    
    print_info "Compilation en cours..."
    if make -j$(nproc); then
        print_success "Compilation réussie!"
    else
        print_error "La compilation a échoué!"
        exit 1
    fi
    
    echo ""
}

# Afficher les informations finales
show_final_info() {
    print_header "Compilation terminée"
    
    if [ -f "bin/GestionStock.exe" ]; then
        local size=$(du -h bin/GestionStock.exe | cut -f1)
        print_success "Exécutable créé: bin/GestionStock.exe ($size)"
        echo ""
        print_info "Pour lancer l'application:"
        echo -e "  ${GREEN}make run${NC}"
        echo -e "  ${GREEN}./bin/GestionStock.exe${NC}"
        echo ""
        print_info "Autres commandes utiles:"
        echo "  make clean      - Nettoyer les fichiers compilés"
        echo "  make clean-all  - Nettoyage complet"
        echo "  make help       - Afficher l'aide"
    else
        print_error "L'exécutable n'a pas été créé!"
        exit 1
    fi
}

# Programme principal
main() {
    clear
    print_header "GestionStock GTK4 - Script de compilation"
    echo ""
    
    check_environment
    check_dependencies
    clean_build
    compile_app
    show_final_info
}

# Lancer le programme principal
main
