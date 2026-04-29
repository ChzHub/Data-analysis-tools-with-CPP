#include "..\\Header\\Sort.hpp"

bool compare(ResidentNode *a, ResidentNode *b, string field)
{
    if (field == "AGE")
        return a->Age <= b->Age;

    if (field == "DISTANCE")
        return a->DailyDistance <= b->DailyDistance;

    if (field == "CARBON")
        return a->CarbonEmissionFactor <= b->CarbonEmissionFactor;

    cout << "Invalid sort field: " << field << endl;
    return a->Age <= b->Age;
}

// this is the bubble sort
//[TODO] still need to make a linked list version

ResidentNode *mergeSort(ResidentNode *head, string field)
{
    if (head == NULL || head->next == NULL)
        return head;

    ResidentNode *slow = head;
    ResidentNode *fast = head->next;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    ResidentNode *mid = slow->next;
    slow->next = NULL;

    ResidentNode *left = mergeSort(head, field);
    ResidentNode *right = mergeSort(mid, field);

    return merge(left, right, field);
}

ResidentNode *merge(ResidentNode *left, ResidentNode *right, string field)
{
    if (!left)
        return right;
    if (!right)
        return left;

    if (compare(left, right, field))
    {
        left->next = merge(left->next, right, field);
        return left;
    }
    else
    {
        right->next = merge(left, right->next, field);
        return right;
    }
}

// i replaced it cause i think may not be the best idea
ResidentNode *insertionSort(ResidentNode *head, string field)
{
    if (head == NULL || head->next == NULL)
        return head;

    ResidentNode *sorted = NULL;
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        ResidentNode *next = curr->next;

        if (sorted == NULL || compare(curr, sorted, field))
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            ResidentNode *temp = sorted;

            while (temp->next != NULL && !compare(curr, temp->next, field))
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
