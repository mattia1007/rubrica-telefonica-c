#ifndef CONTACT_H
#define CONTACT_H

#define NAME_MAX_LEN  50
#define PHONE_MAX_LEN 20
#define EMAIL_MAX_LEN 50

typedef struct Contact {
    char name[NAME_MAX_LEN];
    char phone[PHONE_MAX_LEN];
    char email[EMAIL_MAX_LEN];
    struct Contact* next;
} Contact;

/* Crea un nuovo contatto allocato dinamicamente.
   Restituisce NULL in caso di fallimento dell'allocazione. */
Contact* create_contact(const char* name, const char* phone, const char* email);

#endif
