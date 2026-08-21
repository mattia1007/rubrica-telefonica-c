#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "list.h"
#include "search.h"
#include "file_manager.h"

#define DATA_FILE "contacts.json"

static void read_line(const char* prompt, char* buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

static void print_menu(void) {
    printf("\n========== RUBRICA TELEFONICA ==========\n");
    printf("1. Inserisci nuovo contatto\n");
    printf("2. Visualizza tutti i contatti\n");
    printf("3. Cerca contatto per nome\n");
    printf("4. Modifica contatto\n");
    printf("5. Elimina contatto\n");
    printf("6. Salva su file\n");
    printf("0. Esci\n");
    printf("========================================\n");
    printf("Scelta: ");
}

static void handle_add(Contact** head) {
    char name[NAME_MAX_LEN], phone[PHONE_MAX_LEN], email[EMAIL_MAX_LEN];

    read_line("Nome: ", name, sizeof(name));
    if (name[0] == '\0') {
        printf("Errore: il nome non puo' essere vuoto.\n");
        return;
    }

    read_line("Telefono: ", phone, sizeof(phone));
    if (phone[0] == '\0') {
        printf("Errore: il telefono non puo' essere vuoto.\n");
        return;
    }

    if (find_by_phone(*head, phone) != NULL) {
        printf("Errore: esiste gia' un contatto con questo numero.\n");
        return;
    }

    read_line("Email: ", email, sizeof(email));

    Contact* c = create_contact(name, phone, email);
    if (c != NULL) {
        add_contact(head, c);
        printf("Contatto aggiunto con successo.\n");
    }
}

static void handle_search(const Contact* head) {
    char query[NAME_MAX_LEN];
    read_line("Stringa da cercare: ", query, sizeof(query));
    search_contact(head, query);
}

static void handle_edit(Contact* head) {
    char phone[PHONE_MAX_LEN], new_name[NAME_MAX_LEN], new_email[EMAIL_MAX_LEN];

    read_line("Telefono del contatto da modificare: ", phone, sizeof(phone));
    if (find_by_phone(head, phone) == NULL) {
        printf("Contatto non trovato.\n");
        return;
    }

    read_line("Nuovo nome (invio per non modificare): ",  new_name,  sizeof(new_name));
    read_line("Nuova email (invio per non modificare): ", new_email, sizeof(new_email));

    if (update_contact(head, phone, new_name, new_email)) {
        printf("Contatto aggiornato.\n");
    }
}

static void handle_delete(Contact** head) {
    char phone[PHONE_MAX_LEN];
    read_line("Telefono del contatto da eliminare: ", phone, sizeof(phone));
    if (delete_contact(head, phone)) {
        printf("Contatto eliminato.\n");
    } else {
        printf("Contatto non trovato.\n");
    }
}

int main(void) {
    Contact* head = NULL;

    int loaded = load_contacts(&head, DATA_FILE);
    if (loaded > 0) {
        printf("Caricati %d contatti dal file %s\n", loaded, DATA_FILE);
    }

    char choice_buf[8];
    int running = 1;

    while (running) {
        print_menu();
        read_line("", choice_buf, sizeof(choice_buf));
        int choice = atoi(choice_buf);

        switch (choice) {
            case 1: handle_add(&head);       break;
            case 2: print_contacts(head);    break;
            case 3: handle_search(head);     break;
            case 4: handle_edit(head);       break;
            case 5: handle_delete(&head);    break;
            case 6:
                if (save_contacts(head, DATA_FILE) == 0) {
                    printf("Dati salvati in %s\n", DATA_FILE);
                }
                break;
            case 0: running = 0; break;
            default: printf("Scelta non valida.\n");
        }
    }

    save_contacts(head, DATA_FILE);
    free_list(head);
    printf("Arrivederci.\n");
    return 0;
}
