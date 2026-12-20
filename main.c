/*
Name : Nandini R
Register number : 26018_222
Date : 24-11-2026 to 5-12-2026
Project: Arbitrary Precision Calculator (APC)
Description : 
            Arbitrary Precision Calculator (APC) is a C-based project developed to perform arithmetic operations
            such as addition, subtraction, multiplication, and division on large numbers that exceed the limits of
            standard C data types. It uses Doubly Linked Lists and Dynamic Memory Allocation to store and process 
            individual digits. The project involves modular programming, arithmetic logic implementation,
            and Makefile-based compilation and build management.
 */

#include "apc.h"

int main(int argc, char *argv[])
{
    // DLL pointers for both operands and result
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    // Store signs of both operands
    int sign1 = 1;
    int sign2 = 1;

    // Store sign of final result
    int result_sign = 1;

    // Number of digits after decimal point
    int decimal_places = 0;

    // Validate command-line arguments
    if (cla_validation(argc, argv) == FAILURE)
        return FAILURE;

    // Extract sign of first operand
    if (argv[1][0] == '-')
        sign1 = -1;

    // Extract sign of second operand
    if (argv[3][0] == '-')
        sign2 = -1;

    // Create DLL for first operand
    create_list(argv[1], &head1, &tail1);

    // Check whether first list was created
    if (head1 == NULL)
    {
        printf("Failed to create first operand list\n");
        return FAILURE;
    }

    // Create DLL for second operand
    create_list(argv[3], &head2, &tail2);

    // Check whether second list was created
    if (head2 == NULL)
    {
        printf("Failed to create second operand list\n");

        delete_list(&head1, &tail1);
        return FAILURE;
    }

    // Remove leading zeros from both operands
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // Read the arithmetic operator
    char oper = argv[2][0];

    switch (oper)
    {
        case '+':

        case '-':
        {
            // For subtraction, change the sign of second operand
            if (oper == '-')
                sign2 = -sign2;

            // If both signs are same, perform addition
            if (sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);

                // Result sign will be same as operand signs
                result_sign = sign1;
            }
            else
            {
                // Compare magnitudes of both operands
                int compare = compare_list(head1, head2);

                // If both operands are equal
                if (compare == SAME)
                {
                    // Result of equal magnitudes with opposite signs is zero
                    insert_last(&headR, &tailR, 0);

                    result_sign = 1;
                }

                // If first operand is greater
                else if (compare == OPERAND1)
                {
                    // Subtract second operand from first operand
                    subtraction(tail1, tail2, &headR, &tailR);

                    // Result sign will be first operand's sign
                    result_sign = sign1;
                }

                // If second operand is greater
                else
                {
                    // Subtract first operand from second operand
                    subtraction(tail2, tail1, &headR, &tailR);

                    // Result sign will be second operand's sign
                    result_sign = sign2;
                }
            }

            break;
        }

        case 'x':

        case 'X':
        {
            // Perform multiplication
            multiplication(tail1, tail2, &headR, &tailR);

            // Result is negative if operand signs are different
            result_sign = sign1 * sign2;

            break;
        }

        case '/':
        {
            // Perform division using head pointers
            division(head1, head2, &headR, &tailR);

            // Result is negative if operand signs are different
            result_sign = sign1 * sign2;

            // Display 10 digits after decimal point
            decimal_places = 10;

            break;
        }

        default:
        {
            printf("Invalid operator\n");
            break;
        }
    }

    // Check whether result list was created
    if (headR == NULL)
    {
        printf("Error: Result could not be generated\n");
    }
    else
    {
        // Display final result
        print_result(headR, result_sign, decimal_places);
    }

    // Free memory allocated for all three lists
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return SUCCESS;
}
