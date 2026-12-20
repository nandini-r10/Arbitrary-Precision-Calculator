
#include "apc.h"

/*----------------------------------------------------------
  Function: insert_first()
  Description: Inserts a new digit at the beginning of DLL.
----------------------------------------------------------*/
int insert_first(node **head, node **tail, int data)
{
    // Allocate memory for a new node
    node *new = malloc(sizeof(node));

    if (new == NULL)
        return FAILURE;

    // Store digit in the new node
    new->data = data;

    // Initially, previous pointer will be NULL
    new->prev = NULL;

    // New node points to the current head
    new->next = *head;

    // If list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        // Old head's previous pointer points to new node
        (*head)->prev = new;

        // Update head
        *head = new;
    }

    return SUCCESS;
}


/*----------------------------------------------------------
  Function: insert_last()
  Description: Inserts a new digit at the end of DLL.
----------------------------------------------------------*/
int insert_last(node **head, node **tail, int data)
{
    // Allocate memory for a new node
    node *new = malloc(sizeof(node));

    if (new == NULL)
        return FAILURE;

    // Store digit in the new node
    new->data = data;

    // New node will be the last node
    new->next = NULL;

    // New node's previous pointer points to current tail
    new->prev = *tail;

    // If list is empty
    if (*tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        // Current tail's next points to new node
        (*tail)->next = new;

        // Update tail
        *tail = new;
    }

    return SUCCESS;
}


/*----------------------------------------------------------
  Function: delete_list()
  Description: Deletes all nodes from the DLL.
----------------------------------------------------------*/
int delete_list(node **head, node **tail)
{
    node *temp = *head;

    // Traverse until the end of the list
    while (temp != NULL)
    {
        // Store address of next node
        node *next = temp->next;

        // Free current node
        free(temp);

        // Move to next node
        temp = next;
    }

    // Reset head and tail
    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}


/*----------------------------------------------------------
  Function: print_list()
  Description: Prints all digits from head to tail.
----------------------------------------------------------*/
void print_list(node *head)
{
    // Start from the first node
    node *temp = head;

    while (temp != NULL)
    {
        printf("%d", temp->data);

        // Move to next node
        temp = temp->next;
    }

    printf("\n");
}


/*----------------------------------------------------------
  Function: list_len()
  Description: Counts the number of nodes in DLL.
----------------------------------------------------------*/
int list_len(node *head)
{
    int count = 0;

    node *temp = head;

    while (temp != NULL)
    {
        count++;

        // Move to next node
        temp = temp->next;
    }

    return count;
}


/*----------------------------------------------------------
  Function: compare_list()
  Description: Compares two positive numbers in DLL form.

  Returns:
  SAME     -> Both numbers are equal
  OPERAND1 -> First number is greater
  OPERAND2 -> Second number is greater
----------------------------------------------------------*/
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    // Compare number of digits first
    if (len1 > len2)
        return OPERAND1;

    if (len2 > len1)
        return OPERAND2;

    // If lengths are equal, compare digit by digit
    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return OPERAND1;

        if (head2->data > head1->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }

    return SAME;
}


void remove_pre_zeros(node **head)
{
    // Keep at least one node in the list
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        node *temp = *head;

        // Move head to next node
        *head = (*head)->next;

        // New head's previous pointer becomes NULL
        (*head)->prev = NULL;

        // Free old head
        free(temp);
    }
}

int cla_validation(int argc, char *argv[])
{
    // Check number of command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./apc number1 operator number2\n");
        return FAILURE;
    }

    // Validate operator
    if (argv[2][0] != '+' &&
        argv[2][0] != '-' &&
        argv[2][0] != 'x' &&
        argv[2][0] != 'X' &&
        argv[2][0] != '/')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    // Operator must contain only one character
    if (argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    // Validate first operand
    int i = 0;

    // Allow optional negative or positive sign
    if (argv[1][i] == '-' || argv[1][i] == '+')
        i++;

    // At least one digit must be present
    if (argv[1][i] == '\0')
    {
        printf("Invalid first operand\n");
        return FAILURE;
    }

    // Check every character of first operand
    for (; argv[1][i] != '\0'; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Invalid first operand\n");
            return FAILURE;
        }
    }

    // Validate second operand
    i = 0;

    if (argv[3][i] == '-' || argv[3][i] == '+')
        i++;

    if (argv[3][i] == '\0')
    {
        printf("Invalid second operand\n");
        return FAILURE;
    }

    // Check every character of second operand
    for (; argv[3][i] != '\0'; i++)
    {
        if (argv[3][i] < '0' || argv[3][i] > '9')
        {
            printf("Invalid second operand\n");
            return FAILURE;
        }
    }

    // Check division by zero
    if (argv[2][0] == '/')
    {
        i = 0;

        // Skip optional sign
        if (argv[3][i] == '-' || argv[3][i] == '+')
            i++;

        // Check whether all digits are zero
        int zero = 1;

        for (; argv[3][i] != '\0'; i++)
        {
            if (argv[3][i] != '0')
            {
                zero = 0;
                break;
            }
        }

        if (zero)
        {
            printf("Error: Division by zero\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}


/*----------------------------------------------------------
  Function: create_list()
  Description: Converts an operand into a DLL.

  Each node stores one digit.
  Sign is not stored in the DLL.
----------------------------------------------------------*/
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    // Skip optional positive or negative sign
    if (opr[i] == '-' || opr[i] == '+')
        i++;

    // Insert each digit at the end of DLL
    while (opr[i] != '\0')
    {
        int digit = opr[i] - '0';

        if (insert_last(head, tail, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");

            // Delete partially created list
            delete_list(head, tail);
            return;
        }

        i++;
    }

    // Remove unnecessary leading zeros
    remove_pre_zeros(head);
}


/*----------------------------------------------------------
  Function: print_result()
  Description: Prints result with sign and decimal places.

  decimal_places = 0  -> Integer result
  decimal_places = 10 -> Division result with 10 digits
----------------------------------------------------------*/
void print_result(node *head, int sign, int decimal_places)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    // Calculate total number of digits
    int len = list_len(head);

    // Check whether result is zero
    int is_zero = 1;
    node *temp = head;

    while (temp != NULL)
    {
        if (temp->data != 0)
        {
            is_zero = 0;
            break;
        }

        temp = temp->next;
    }

    // Print negative sign only for non-zero results
    if (sign < 0 && !is_zero)
        printf("-");

    // Print integer result directly
    if (decimal_places <= 0)
    {
        print_list(head);
        return;
    }

    // If digits are fewer than or equal to decimal places
    if (len <= decimal_places)
    {
        printf("0.");

        // Print leading zeros after decimal point
        for (int i = 0; i < decimal_places - len; i++)
            printf("0");

        // Print actual digits
        temp = head;

        while (temp != NULL)
        {
            printf("%d", temp->data);
            temp = temp->next;
        }
    }
    else
    {
        // Position where decimal point should appear
        int point_position = len - decimal_places;
        int count = 0;

        temp = head;

        while (temp != NULL)
        {
            // Print decimal point at required position
            if (count == point_position)
                printf(".");

            printf("%d", temp->data);

            count++;
            temp = temp->next;
        }
    }

    printf("\n");
}
