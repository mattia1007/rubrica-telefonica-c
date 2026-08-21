#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "contact.h"
#include "list.h"
#include "search.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT(cond, name) do { \
    if (cond) { printf("[OK]   %s\n", name); tests_passed++; } \
    else      { printf("[FAIL] %s\n", name); tests_failed++; } \
} while (0)

static void test_create_contact(void) {
    Contact* c = create_contact("Mario", "123", "mario@email.com");
    ASSERT(c != NULL, "create_contact ritorna non NULL");
    ASSERT(strcmp(c->name, "Mario") == 0, "create_contact imposta name");
    ASSERT(c->next == NULL, "create_contact imposta next a NULL");
    free(c);
}

static void test_add_contact(void) {
    Contact* list = NULL;
    Contact* c = create_contact("Luca", "456", "luca@email.com");
    add_contact(&list, c);
    ASSERT(list != NULL, "add_contact aggiorna head");
    ASSERT(strcmp(list->name, "Luca") == 0, "add_contact inserisce in testa");
    free_list(list);
}

static void test_find_by_phone(void) {
    Contact* list = NULL;
    add_contact(&list, create_contact("A", "111", "a@x.it"));
    add_contact(&list, create_contact("B", "222", "b@x.it"));
    ASSERT(find_by_phone(list, "222") != NULL, "find_by_phone trova esistente");
    ASSERT(find_by_phone(list, "999") == NULL, "find_by_phone su mancante ritorna NULL");
    free_list(list);
}

static void test_delete_contact(void) {
    Contact* list = NULL;
    add_contact(&list, create_contact("A", "111", "a@x.it"));
    add_contact(&list, create_contact("B", "222", "b@x.it"));
    ASSERT(delete_contact(&list, "111") == 1, "delete_contact rimuove esistente");
    ASSERT(find_by_phone(list, "111") == NULL, "contatto eliminato non piu' trovato");
    ASSERT(count_contacts(list) == 1, "count corretto dopo eliminazione");
    free_list(list);
}

int main(void) {
    test_create_contact();
    test_add_contact();
    test_find_by_phone();
    test_delete_contact();
    printf("\nTotale: %d superati, %d falliti\n", tests_passed, tests_failed);
    return tests_failed == 0 ? 0 : 1;
}
