#include <stdio.h>
#include <string.h>
#include "search.h"

int search_contact(const Contact* head, const char* query) {
    if (head == NULL || query == NULL) return 0;

    const Contact* current = head;
    int matches = 0;

    printf("\n--- Risultati ricerca per \"%s\" ---\n", query);
    while (current != NULL) {
        if (strstr(current->name, query) != NULL) {
            printf("Nome:     %s\n", current->name);
            printf("Telefono: %s\n", current->phone);
            printf("Email:    %s\n\n", current->email);
            matches++;
        }
        current = current->next;
    }

    if (matches == 0) {
        printf("Nessun contatto trovato.\n\n");
    } else {
        printf("Trovati %d contatto/i.\n\n", matches);
    }
    return matches;
}

Contact* find_by_phone(Contact* head, const char* phone) {
    if (phone == NULL) return NULL;
    Contact* current = head;
    while (current != NULL) {
        if (strcmp(current->phone, phone) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}
