#ifndef PDF_INVOICE_H
#define PDF_INVOICE_H

#include "database.h"
#include <stdbool.h>

// Generate PDF invoice for a sale
bool pdf_generate_invoice(Vente *vente, const char *output_path);

// Generate invoice filename from sale ID
char* pdf_get_invoice_filename(int sale_id);

#endif // PDF_INVOICE_H
