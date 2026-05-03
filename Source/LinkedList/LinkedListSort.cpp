#include "../../Header/LinkedListSort.hpp"

// Compare two nodes based on selected field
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

// Bubble sort
ResidentNode *bubbleSort(ResidentNode *head, string field, int &comparisons)
{
    if (!head || !head->next)
        return head;

    bool swapped;
    ResidentNode *ptr;

    do
    {
        swapped = false;
        ptr = head;

        while (ptr->next != NULL)
        {
            comparisons++;

            // Check if nodes are in wrong order
            if (!compare(ptr, ptr->next, field))
            {
                // Swap adjacent nodes
                ResidentNode *temp = ptr->next;
                ptr->next = temp->next;

                // Handle head swap
                if (ptr == head)
                {
                    head = temp;
                }
                else
                {
                    // Find previous node to reconnect links
                    ResidentNode *prev = head;
                    while (prev->next != ptr)
                    {
                        prev = prev->next;
                    }
                    prev->next = temp;
                }

                temp->next = ptr;

                swapped = true;
            }
            else
            {
                ptr = ptr->next;
            }
        }

    } while (swapped);

    return head;
}

// Merge sort
ResidentNode *mergeSort(ResidentNode *head, string field, int &comparisons, int depth, int &maxDepth)
{
    if (!head || !head->next)
    {
        if (depth > maxDepth)
        {
            maxDepth = depth;
        }
        return head;
    }

    // Find middle using slow/fast pointer
    ResidentNode *slow = head;
    ResidentNode *fast = head->next;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Split list into two halves
    ResidentNode *mid = slow->next;
    slow->next = nullptr;

    ResidentNode *left = mergeSort(head, field, comparisons, depth + 1, maxDepth);
    ResidentNode *right = mergeSort(mid, field, comparisons, depth + 1, maxDepth);

    return merge(left, right, field, comparisons);
}

ResidentNode *merge(ResidentNode *left, ResidentNode *right, string field, int &comparisons)
{
    if (!left)
        return right;
    if (!right)
        return left;

    comparisons++;

    // Pick smaller element and recurse
    if (compare(left, right, field))
    {
        left->next = merge(left->next, right, field, comparisons);
        return left;
    }
    else
    {
        right->next = merge(left, right->next, field, comparisons);
        return right;
    }
}

// Quick sort
ResidentNode *quickSort(ResidentNode *head, string field, int &comparisons, int depth, int &maxDepth)
{
    if (!head || !head->next)
    {
        if (depth > maxDepth)
        {
            maxDepth = depth;
        }
        return head;
    }

    ResidentNode *pivot = head;
    ResidentNode *less = nullptr;
    ResidentNode *greaterOrEqual = nullptr;

    ResidentNode *curr = head->next;
    pivot->next = nullptr; // detach pivot

    while (curr)
    {
        ResidentNode *next = curr->next;
        curr->next = nullptr;

        comparisons++;

        // Select comparison value based on field
        double currVal, pivotVal;
        if (field == "AGE")
        {
            currVal = curr->Age;
            pivotVal = pivot->Age;
        }
        else if (field == "DISTANCE")
        {
            currVal = curr->DailyDistance;
            pivotVal = pivot->DailyDistance;
        }
        else
        {
            currVal = curr->CarbonEmissionFactor;
            pivotVal = pivot->CarbonEmissionFactor;
        }

        // Partition into less or greater/equal
        if (currVal < pivotVal)
        {
            curr->next = less;
            less = curr;
        }
        else
        {
            curr->next = greaterOrEqual;
            greaterOrEqual = curr;
        }

        curr = next;
    }

    // Recursively sort partitions
    less = quickSort(less, field, comparisons, depth + 1, maxDepth);
    greaterOrEqual = quickSort(greaterOrEqual, field, comparisons, depth + 1, maxDepth);

    // Reconnect lists
    ResidentNode *newHead = nullptr;
    if (less)
    {
        newHead = less;
        ResidentNode *temp = less;
        while (temp->next)
            temp = temp->next;
        temp->next = pivot;
    }
    else
    {
        newHead = pivot;
    }

    pivot->next = greaterOrEqual;

    return newHead;
}
