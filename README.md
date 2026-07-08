# Data Structures A2 - Delivery Order Management System

**Author:** Julia Bandeira

## Description

C application that implements a delivery order management system using a
**doubly linked list**, with interaction through a text-based menu.

## Data structures

```c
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
```

Each node in the list stores the order data and points to both the previous
and the next node, allowing the list to be traversed in both directions.

## Features

| Option | Function                                         |
|--------|---------------------------------------------------|
| 1      | Insert priority order (beginning of the list)       |
| 2      | Insert regular order (end of the list)              |
| 3      | Remove order by ID (order cancellation)             |
| 4      | Display orders from beginning to end                |
| 5      | Display orders from end to beginning                |
| 6      | Exit the program (frees all allocated memory)       |

## Edge cases handled

- Empty list (when displaying or removing)
- Removing the first order in the list
- Removing the last order in the list
- Removing an order in the middle of the list
- Order not found
- Duplicate order ID (prevents two orders with the same ID)
- Memory allocation failure (malloc)

## How to compile and run

In the terminal, inside the project folder:

```bash
gcc -Wall -o order_system main.c
./order_system
```

On Windows (using MinGW/Code::Blocks compiler):

```bash
gcc -Wall -o order_system.exe main.c
order_system.exe
```

## Files

- `main.c` — complete application source code
- `README.md` — this file
