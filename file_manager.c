#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_manager.h"
#include "list.h"

int save_contacts(const Contact* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Errore: impossibile aprire il file %s in scrittura\n", filename);
        return -1;
    }

    fprintf(file, "[\n");
    const Contact* current = head;
    while (current != NULL) {
        fprintf(file,
                "  {\n"
                "    \"name\": \"%s\",\n"
                "    \"phone\": \"%s\",\n"
                "    \"email\": \"%s\"\n"
                "  }",
                current->name,
                current->phone,
                current->email);
        if (current->next != NULL) {
            fprintf(file, ",");
        }
        fprintf(file, "\n");
        current = current->next;
    }
    fprintf(file, "]\n");

    fclose(file);
    return 0;
}

/* Estrae il valore di una chiave JSON da una riga di tipo:
       "key": "value"
   Restituisce 1 se trovato, 0 altrimenti. */
static int extract_value(const char* line, const char* key, char* out, size_t out_size) {
    const char* k = strstr(line, key);
    if (k == NULL) return 0;
    const char* colon = strchr(k, ':');
    if (colon == NULL) return 0;
    const char* first_quote = strchr(colon, '"');
    if (first_quote == NULL) return 0;
    const char* second_quote = strchr(first_quote + 1, '"');
    if (second_quote == NULL) return 0;

    size_t len = second_quote - first_quote - 1;
    if (len >= out_size) len = out_size - 1;
    strncpy(out, first_quote + 1, len);
    out[len] = '\0';
    return 1;
}

int load_contacts(Contact** head, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        /* Il file potrebbe non esistere al primo avvio: non e' un errore. */
        return 0;
    }

    char line[256];
    char name[NAME_MAX_LEN]   = "";
    char phone[PHONE_MAX_LEN] = "";
    char email[EMAIL_MAX_LEN] = "";
    int loaded = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        extract_value(line, "\"name\"",  name,  sizeof(name));
        extract_value(line, "\"phone\"", phone, sizeof(phone));
        extract_value(line, "\"email\"", email, sizeof(email));

        if (strchr(line, '}') != NULL && phone[0] != '\0') {
            Contact* c = create_contact(name, phone, email);
            if (c != NULL) {
                add_contact(head, c);
                loaded++;
            }
            name[0] = phone[0] = email[0] = '\0';
        }
    }

    fclose(file);
    return loaded;
}
