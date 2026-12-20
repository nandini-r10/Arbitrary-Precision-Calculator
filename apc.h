
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


// Return status macros
#define SUCCESS       1
#define FAILURE       0

// Comparison result macros
#define SAME          0
#define OPERAND1      1
#define OPERAND2      2

// Structure for Doubly Linked List
// Each node stores one digit of the number
typedef struct node
{
    struct node *prev;   // Address of previous node
    int data;            // Stores one digit (0 to 9)
    struct node *next;   // Address of next node
} node;


// Arithmetic operation function declarations

// Addition of two numbers
void addition(node *tail1, node *tail2, node **headR, node **tailR);

// Subtraction of two numbers
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);

// Multiplication of two numbers
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);

// Division of two numbers
void division(node *head1, node *head2, node **headR, node **tailR);


// Command-line argument validation
int cla_validation(int argc, char *argv[]);

// Convert an operand into a Doubly Linked List
void create_list(char *opr, node **head, node **tail);


// Doubly Linked List basic operations

// Insert a digit at the beginning
int insert_first(node **head, node **tail, int data);

// Insert a digit at the end
int insert_last(node **head, node **tail, int data);

// Delete the complete linked list
int delete_list(node **head, node **tail);

// Display the linked list
void print_list(node *head);


// Utility functions

// Compare two numbers represented by linked lists
int compare_list(node *head1, node *head2);

// Count the number of nodes in a linked list
int list_len(node *head);

// Remove leading zeros from a number
void remove_pre_zeros(node **head);

// Print the final result with sign and decimal places
void print_result(node *head, int sign, int decimal_places);

#endif
