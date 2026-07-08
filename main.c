#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Order {
    int id;
    char customer[100];
    float value;
    char status[50];
} Order;

typedef struct Node {
    Order data;
    struct Node *previous;
    struct Node *next;
} Node;

Node* create_node(int id, const char *customer, float value, const char *status) {
    Node *new_node = (Node*) malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    new_node->data.id = id;
    strcpy(new_node->data.customer, customer);
    new_node->data.value = value;
    strcpy(new_node->data.status, status);
    new_node->previous = NULL;
    new_node->next = NULL;
    return new_node;
}

int id_exists(Node *list, int id) {
    while (list != NULL) {
        if (list->data.id == id) return 1;
        list = list->next;
    }
    return 0;
}

void insert_beginning(Node **list, int id, const char *customer, float value, const char *status) {
    Node *new_node = create_node(id, customer, value, status);
    if (*list == NULL) {
        *list = new_node;
    } else {
        new_node->next = *list;
        (*list)->previous = new_node;
        *list = new_node;
    }
    printf("Order #%d inserted at the beginning of the list.\n", id);
}

void insert_end(Node **list, int id, const char *customer, float value, const char *status) {
    Node *new_node = create_node(id, customer, value, status);
    if (*list == NULL) {
        *list = new_node;
    } else {
        Node *current = *list;
        while (current->next != NULL)
            current = current->next;
        current->next = new_node;
        new_node->previous = current;
    }
    printf("Order #%d inserted at the end of the list.\n", id);
}

void remove_order(Node **list, int id) {
    if (*list == NULL) {
        printf("Empty list. No order to remove.\n");
        return;
    }

    Node *current = *list;
    while (current != NULL && current->data.id != id)
        current = current->next;

    if (current == NULL) {
        printf("Order #%d not found.\n", id);
        return;
    }

    if (current->previous == NULL) {
        *list = current->next;
        if (*list != NULL)
            (*list)->previous = NULL;
    }
    else if (current->next == NULL) {
        current->previous->next = NULL;
    }
    else {
        current->previous->next = current->next;
        current->next->previous = current->previous;
    }

    free(current);
    printf("Order #%d successfully removed.\n", id);
}

void display_beginning_to_end(Node *list) {
    if (list == NULL) {
        printf("No orders in the list.\n");
        return;
    }
    Node *current = list;
    while (current != NULL) {
        printf("ID: %d | Customer: %s | Value: $%.2f | Status: %s\n",
               current->data.id, current->data.customer,
               current->data.value, current->data.status);
        current = current->next;
    }
}

void display_end_to_beginning(Node *list) {
    if (list == NULL) {
        printf("No orders in the list.\n");
        return;
    }
    Node *current = list;
    while (current->next != NULL)
        current = current->next;
    while (current != NULL) {
        printf("ID: %d | Customer: %s | Value: $%.2f | Status: %s\n",
               current->data.id, current->data.customer,
               current->data.value, current->data.status);
        current = current->previous;
    }
}

void free_list(Node **list) {
    Node *current = *list;
    Node *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    *list = NULL;
}

int main() {
    Node *list = NULL;
    int option;
    int id;
    char customer[100];
    float value;
    char status[50];

    do {
        printf("\n--- MENU ---\n");
        printf("1. Insert priority order (beginning)\n");
        printf("2. Insert regular order (end)\n");
        printf("3. Remove order by ID\n");
        printf("4. Display orders (beginning to end)\n");
        printf("5. Display orders (end to beginning)\n");
        printf("6. Exit\n");
        printf("Option: ");
        scanf("%d", &option);
        getchar();

        switch (option) {

            case 1:
                printf("Order ID: ");
                scanf("%d", &id);
                getchar();
                if (id_exists(list, id)) {
                    printf("Error: an order with ID %d already exists.\n", id);
                    break;
                }
                printf("Customer name: ");
                fgets(customer, 100, stdin);
                customer[strcspn(customer, "\n")] = '\0';
                printf("Total value: ");
                scanf("%f", &value);
                getchar();
                printf("Status: ");
                fgets(status, 50, stdin);
                status[strcspn(status, "\n")] = '\0';
                insert_beginning(&list, id, customer, value, status);
                break;

            case 2:
                printf("Order ID: ");
                scanf("%d", &id);
                getchar();
                if (id_exists(list, id)) {
                    printf("Error: an order with ID %d already exists.\n", id);
                    break;
                }
                printf("Customer name: ");
                fgets(customer, 100, stdin);
                customer[strcspn(customer, "\n")] = '\0';
                printf("Total value: ");
                scanf("%f", &value);
                getchar();
                printf("Status: ");
                fgets(status, 50, stdin);
                status[strcspn(status, "\n")] = '\0';
                insert_end(&list, id, customer, value, status);
                break;

            case 3:
                printf("Order ID to remove: ");
                scanf("%d", &id);
                getchar();
                remove_order(&list, id);
                break;

            case 4:
                printf("\n-- Orders from beginning to end --\n");
                display_beginning_to_end(list);
                break;

            case 5:
                printf("\n-- Orders from end to beginning --\n");
                display_end_to_beginning(list);
                break;

            case 6:
                free_list(&list);
                printf("Program terminated.\n");
                break;

            default:
                printf("Invalid option.\n");
        }

    } while (option != 6);

    return 0;
}
