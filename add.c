
#include "apc.h"

/*----------------------------------------------------------
  Function: addition()

  Description:
  Adds two numbers represented by Doubly Linked Lists.

  Parameters:
  tail1 -> Last node of first operand
  tail2 -> Last node of second operand
  headR -> Address of result list head
  tailR -> Address of result list tail

  Example:
  123 + 456 = 579
----------------------------------------------------------*/

void addition(node *tail1, node *tail2,
              node **headR, node **tailR)
{
    int sum;
    int carry = 0;

    // Temporary pointers to traverse both operands
    node *temp1 = tail1;
    node *temp2 = tail2;

    // Continue until both operands are completely traversed
    // and no carry is left
    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        // Start with carry from previous addition
        sum = carry;

        // Add digit of first operand if available
        if (temp1 != NULL)
        {
            sum = sum + temp1->data;

            // Move towards the previous digit
            temp1 = temp1->prev;
        }

        // Add digit of second operand if available
        if (temp2 != NULL)
        {
            sum = sum + temp2->data;

            // Move towards the previous digit
            temp2 = temp2->prev;
        }

        // Calculate carry
        carry = sum / 10;

        // Calculate digit to be stored in result
        int digit = sum % 10;

        // Insert digit at beginning of result DLL
        // because we are calculating from right to left
        if (insert_first(headR, tailR, digit) == FAILURE)
        {
            printf("Memory allocation failed during addition\n");

            // Delete partially created result list
            delete_list(headR, tailR);
            return;
        }
    }

    // Remove unnecessary leading zeros
    remove_pre_zeros(headR);
}
