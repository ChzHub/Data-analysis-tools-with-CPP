#include "../Header/assignment.hpp"

// ResidentNode *mergeSort(ResidentNode *head)
// {
//     if (head == NULL || head->next == NULL)
//         return head;

//     ResidentNode *slow = head;
//     ResidentNode *fast = head;

//     while (fast && fast->next)
//     {
//         slow = slow->next;
//         fast = fast->next->next;
//     }

//     ResidentNode *mid = slow->next;
//     slow->next = NULL;

//     ResidentNode *left = mergeSort(head);
//     ResidentNode *right = mergeSort(mid);

//     return merge(left, right);
// }

// i replaced it cause i think may not be the best idea
ResidentNode *insertionSort(ResidentNode *head)
{
    if (head == NULL || head->next == NULL)
        return head;

    ResidentNode *sorted = NULL;
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        ResidentNode *next = curr->next;

        if (sorted == NULL || curr->Age < sorted->Age)
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            ResidentNode *temp = sorted;

            while (temp->next != NULL && temp->next->Age < curr->Age)
            {
                temp = temp->next;
            }

            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    return sorted;
}