#include "pdf_invoice.h"
#include <cairo.h>
#include <cairo-pdf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#ifdef _WIN32
    #include <direct.h>  // For _mkdir on Windows
#else
    #include <sys/types.h>  // For mkdir on POSIX
#endif

#define PAGE_WIDTH 595.0   // A4 width in points
#define PAGE_HEIGHT 842.0  // A4 height in points
#define MARGIN 50.0

// Draw text with specified font
static void draw_text(cairo_t *cr, const char *text, double x, double y, 
                     const char *font, double size, double r, double g, double b) {
    cairo_select_font_face(cr, font, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_set_source_rgb(cr, r, g, b);
    cairo_move_to(cr, x, y);
    cairo_show_text(cr, text);
}

// Draw bold text
static void draw_text_bold(cairo_t *cr, const char *text, double x, double y, 
                          const char *font, double size, double r, double g, double b) {
    cairo_select_font_face(cr, font, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, size);
    cairo_set_source_rgb(cr, r, g, b);
    cairo_move_to(cr, x, y);
    cairo_show_text(cr, text);
}

// Draw line
static void draw_line(cairo_t *cr, double x1, double y1, double x2, double y2, 
                     double width, double r, double g, double b) {
    cairo_set_source_rgb(cr, r, g, b);
    cairo_set_line_width(cr, width);
    cairo_move_to(cr, x1, y1);
    cairo_line_to(cr, x2, y2);
    cairo_stroke(cr);
}

// Draw rectangle
static void draw_rect(cairo_t *cr, double x, double y, double width, double height,
                     double r, double g, double b, bool fill) {
    cairo_set_source_rgb(cr, r, g, b);
    cairo_rectangle(cr, x, y, width, height);
    if (fill) {
        cairo_fill(cr);
    } else {
        cairo_stroke(cr);
    }
}

bool pdf_generate_invoice(Vente *vente, const char *output_path) {
    if (!vente || !output_path) {
        return false;
    }
    
    // Create PDF surface
    cairo_surface_t *surface = cairo_pdf_surface_create(output_path, PAGE_WIDTH, PAGE_HEIGHT);
    if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
        fprintf(stderr, "Erreur: Impossible de créer le fichier PDF\n");
        return false;
    }
    
    cairo_t *cr = cairo_create(surface);
    
    // Header background
    draw_rect(cr, 0, 0, PAGE_WIDTH, 120, 0.4, 0.49, 0.92, true);
    
    // Company name
    draw_text_bold(cr, "GESTIONSTOCK", MARGIN, 50, "Sans", 28, 1.0, 1.0, 1.0);
    draw_text(cr, "Systeme de Gestion de Stock", MARGIN, 75, "Sans", 12, 1.0, 1.0, 1.0);
    
    // Invoice title
    draw_text_bold(cr, "FACTURE", PAGE_WIDTH - MARGIN - 100, 50, "Sans", 24, 1.0, 1.0, 1.0);
    
    // Invoice number
    char invoice_num[50];
    snprintf(invoice_num, sizeof(invoice_num), "N° %06d", vente->id);
    draw_text(cr, invoice_num, PAGE_WIDTH - MARGIN - 100, 75, "Sans", 12, 1.0, 1.0, 1.0);
    
    // Company info
    double y_pos = 150;
    draw_text_bold(cr, "Entreprise:", MARGIN, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    y_pos += 20;
    draw_text(cr, "GestionStock SARL", MARGIN, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    y_pos += 15;
    draw_text(cr, "123 Avenue Principale", MARGIN, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    y_pos += 15;
    draw_text(cr, "Ville, Pays", MARGIN, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    y_pos += 15;
    draw_text(cr, "Tel: +XXX XX XX XX XX", MARGIN, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    
    // Client info
    y_pos = 150;
    draw_text_bold(cr, "Client:", PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    y_pos += 20;
    if (strlen(vente->client) > 0) {
        draw_text(cr, vente->client, PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    } else {
        draw_text(cr, "Client Standard", PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    }
    
    // Date
    y_pos += 30;
    char date_label[100];
    snprintf(date_label, sizeof(date_label), "Date: %s", vente->date);
    draw_text(cr, date_label, PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 10, 0.3, 0.3, 0.3);
    
    // Table header
    y_pos = 280;
    draw_rect(cr, MARGIN, y_pos, PAGE_WIDTH - 2*MARGIN, 30, 0.95, 0.95, 0.95, true);
    draw_rect(cr, MARGIN, y_pos, PAGE_WIDTH - 2*MARGIN, 30, 0.8, 0.8, 0.8, false);
    
    draw_text_bold(cr, "Description", MARGIN + 10, y_pos + 20, "Sans", 11, 0.2, 0.2, 0.2);
    draw_text_bold(cr, "Quantite", PAGE_WIDTH - MARGIN - 250, y_pos + 20, "Sans", 11, 0.2, 0.2, 0.2);
    draw_text_bold(cr, "Prix Unit.", PAGE_WIDTH - MARGIN - 150, y_pos + 20, "Sans", 11, 0.2, 0.2, 0.2);
    draw_text_bold(cr, "Total", PAGE_WIDTH - MARGIN - 80, y_pos + 20, "Sans", 11, 0.2, 0.2, 0.2);
    
    // Table content
    y_pos += 30;
    draw_line(cr, MARGIN, y_pos, PAGE_WIDTH - MARGIN, y_pos, 1, 0.8, 0.8, 0.8);
    
    y_pos += 25;
    draw_text(cr, vente->produit_nom, MARGIN + 10, y_pos, "Sans", 10, 0.2, 0.2, 0.2);
    
    char qty_text[20];
    snprintf(qty_text, sizeof(qty_text), "%d", vente->quantite);
    draw_text(cr, qty_text, PAGE_WIDTH - MARGIN - 250, y_pos, "Sans", 10, 0.2, 0.2, 0.2);
    
    char prix_text[30];
    snprintf(prix_text, sizeof(prix_text), "%.0f FCFA", vente->prix_unitaire);
    draw_text(cr, prix_text, PAGE_WIDTH - MARGIN - 150, y_pos, "Sans", 10, 0.2, 0.2, 0.2);
    
    char total_text[30];
    snprintf(total_text, sizeof(total_text), "%.0f FCFA", vente->total);
    draw_text(cr, total_text, PAGE_WIDTH - MARGIN - 80, y_pos, "Sans", 10, 0.2, 0.2, 0.2);
    
    y_pos += 15;
    draw_line(cr, MARGIN, y_pos, PAGE_WIDTH - MARGIN, y_pos, 1, 0.8, 0.8, 0.8);
    
    // Totals section
    y_pos += 40;
    draw_text_bold(cr, "Sous-total:", PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    draw_text(cr, total_text, PAGE_WIDTH - MARGIN - 80, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    
    y_pos += 25;
    draw_text_bold(cr, "TVA (0%):", PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    draw_text(cr, "0 FCFA", PAGE_WIDTH - MARGIN - 80, y_pos, "Sans", 11, 0.2, 0.2, 0.2);
    
    y_pos += 25;
    draw_line(cr, PAGE_WIDTH - MARGIN - 200, y_pos - 5, PAGE_WIDTH - MARGIN, y_pos - 5, 2, 0.2, 0.2, 0.2);
    
    y_pos += 5;
    draw_text_bold(cr, "TOTAL:", PAGE_WIDTH - MARGIN - 200, y_pos, "Sans", 14, 0.0, 0.4, 0.0);
    draw_text_bold(cr, total_text, PAGE_WIDTH - MARGIN - 80, y_pos, "Sans", 14, 0.0, 0.4, 0.0);
    
    // Footer
    y_pos = PAGE_HEIGHT - 100;
    draw_line(cr, MARGIN, y_pos, PAGE_WIDTH - MARGIN, y_pos, 1, 0.8, 0.8, 0.8);
    
    y_pos += 20;
    draw_text(cr, "Merci pour votre confiance!", MARGIN, y_pos, "Sans", 10, 0.4, 0.4, 0.4);
    
    y_pos += 20;
    draw_text(cr, "Conditions de paiement: Paiement a la livraison", MARGIN, y_pos, "Sans", 9, 0.5, 0.5, 0.5);
    
    y_pos += 15;
    draw_text(cr, "Cette facture est generee automatiquement par GestionStock", MARGIN, y_pos, "Sans", 8, 0.6, 0.6, 0.6);
    
    // Cleanup
    cairo_destroy(cr);
    cairo_surface_finish(surface);
    cairo_surface_destroy(surface);
    
    printf("Facture PDF generee: %s\n", output_path);
    return true;
}

char* pdf_get_invoice_filename(int sale_id) {
    char *filename = malloc(100);
    #ifdef _WIN32
        _mkdir("factures");
    #else
        mkdir("factures", 0777);
    #endif
    
    if (filename) {
        snprintf(filename, 100, "factures/facture_%06d.pdf", sale_id);
    }
    return filename;
}
