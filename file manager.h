#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "contact.h"

int save_contacts(const Contact* head, const char* filename);
int load_contacts(Contact** head, const char* filename);

#endif
