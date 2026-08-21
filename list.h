#ifndef LIST_H
#define LIST_H

#include "contact.h"

void add_contact(Contact** head, Contact* new_contact);
void print_contacts(const Contact* head);
int  delete_contact(Contact** head, const char* phone);
int  update_contact(Contact* head, const char* phone,
                    const char* new_name, const char* new_email);
void free_list(Contact* head);
int  count_contacts(const Contact* head);

#endif
