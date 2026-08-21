#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

void add_contact(Contact** head, Contact* new_contact) {
    if (new_contact == NULL || head == NULL) return;
    new_contact->next = *head;
    *head = new_contact;
}

void print_contacts(const Contact* head) {
    if (head == NULL) {
        printf("\nLa rubrica e' vuota.\n\n");
        return;
    }

    const Contact* current = head;
    int index = 1;
    printf("\n========== ELENCO CONTATTI ==========\n");
    while (current != NULL) {
        printf("--- Contatto %d ---\n", index++);
        printf("Nome:     %s\n", current->name);
        printf("Telefono: %s\n", current->phone);
        printf("Email:    %s\n\n", current->email);
        current = current->next;
    }
    printf("=====================================\n\n");
}

int delete_contact(Contact** head, const char* phone) {
    if (head == NULL || *head == NULL || phone == NULL) return 0;

    Contact* current = *head;
    Contact* prev = NULL;

    while (current != NULL) {
        if (strcmp(current->phone, phone) == 0) {
            if (prev == NULL) {
                *head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

int update_contact(Contact* head, const char* phone,
                   const char* new_name, const char* new_email) {
    Contact* current = head;
    while (current != NULL) {
        if (strcmp(current->phone, phone) == 0) {
            if (new_name != NULL && new_name[0] != '\0') {
                strncpy(current->name, new_name, NAME_MAX_LEN - 1);
                current->name[NAME_MAX_LEN - 1] = '\0';
            }
            if (new_email != NULL && new_email[0] != '\0') {
                strncpy(current->email, new_email, EMAIL_MAX_LEN - 1);
                current->email[EMAIL_MAX_LEN - 1] = '\0';
            }
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void free_list(Contact* head) {
    Contact* current = head;
    while (current != NULL) {
        Contact* tmp = current;
        current = current->next;
        free(tmp);
    }
}

int count_contacts(const Contact* head) {
    int count = 0;
    const Contact* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}
