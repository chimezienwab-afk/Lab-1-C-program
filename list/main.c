#include <stdio.h>
#include <stdlib.h>
#include "list.h"

int main() {
    printf("--- Starting Linked List Tests ---\n\n");

    // 1. Test Allocation and Initial Length
    printf("1. Allocating list...\n");
    list_t *mylist = list_alloc();
    printf("Current length: %d (Expected: 0)\n\n", list_length(mylist));

    // 2. Test Adding to Front
    printf("2. Adding 10, 20, and 30 to the front...\n");
    list_add_to_front(mylist, 10);
    list_add_to_front(mylist, 20);
    list_add_to_front(mylist, 30);
    
    // 3. Test Length and Printing
    // Note: Because we add to the front, 30 was added last, so it should be first!
    printf("Current length: %d (Expected: 3)\n", list_length(mylist));
    printf("List contents: ");
    list_print(mylist); // Expected: 30 -> 20 -> 10 -> NULL
    printf("\n");

    // 4. Test String Representation
    printf("4. Testing listToString...\n");
    char *list_str = listToString(mylist);
    printf("String output: %s\n\n", list_str);
    free(list_str); // listToString uses malloc, so we must free the returned string!

    // 5. Clean up
    printf("5. Freeing list...\n");
    list_free(mylist);
    printf("Done! If you see this, there were no segmentation faults.\n");

    return 0;
}