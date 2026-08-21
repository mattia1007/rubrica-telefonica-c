#ifndef SEARCH_H
#define SEARCH_H

#include "contact.h"

int      search_contact(const Contact* head, const char* query);
Contact* find_by_phone(Contact* head, const char* phone);

#endif
