#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"

Contact* create_contact(const char* name, const char* phone, const char* email) {
    if (name == NULL || phone == NULL || email == NULL) {
        return NULL;
    }

    Contact* new_contact = (Contact*)malloc(sizeof(Contact));
    if (new_contact == NULL) {
        fprintf(stderr, "Errore: allocazione memoria fallita\n");
        return NULL;
    }

    strncpy(new_contact->name, name, NAME_MAX_LEN - 1);
    new_contact->name[NAME_MAX_LEN - 1] = '\0';

    strncpy(new_contact->phone, phone, PHONE_MAX_LEN - 1);
    new_contact->phone[PHONE_MAX_LEN - 1] = '\0';

    strncpy(new_contact->email, email, EMAIL_MAX_LEN - 1);
    new_contact->email[EMAIL_MAX_LEN - 1] = '\0';

    new_contact->next = NULL;
    return new_contact;
}
