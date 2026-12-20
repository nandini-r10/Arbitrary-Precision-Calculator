
#include "apc.h"

/*----------------------------------------------------------
  Function: subtraction()

  Description:
  Subtracts second operand from first operand.

  Parameters:
  tail1 -> Last node of greater operand
  tail2 -> Last node of smaller operand
  headR -> Address of result list head
  tailR -> Address of result list tail

  Example:
  789 - 456 = 333

  Note:
  First operand must be greater than or equal to
  second operand.
----------------------------------------------------------*/

void subtraction(node *tail1, node *tail2,
                 node **headR, node **tailR)
{
    int diff;
    int borrow = 0;

    // Temporary pointers to traverse both operands
    node *temp1 = tail1;
    node *temp2 = tail2;

    // Continue until all digits of first operand are processed
    while (temp1 != NULL)
    {
        // Take current digit of first operand
        diff = temp1->data - borrow;

        // Subtract second operand's digit if available
        if (temp2 != NULL)
        {
            diff = diff - temp2->data;

            // Move to previous digit of second operand
            temp2 = temp2->prev;
        }

        // Check whether borrowing is required
        if (diff < 0)
        {
            // Borrow 1 from the next higher digit
            diff = diff + 10;

            // Set borrow for next iteration
            borrow = 1;
        }
        else
        {
            // No borrow required
            borrow = 0;
        }

        // Insert calculated digit at beginning of result DLL
        if (insert_first(headR, tailR, diff) == FAILURE)
        {
            printf("Memory allocation failed during subtraction\n");

            // Delete partially created result list
            delete_list(headR, tailR);
            return;
        }

        // Move to previous digit of first operand
        temp1 = temp1->prev;
    }

    // Remove unnecessary leading zeros
    remove_pre_zeros(headR);
}
