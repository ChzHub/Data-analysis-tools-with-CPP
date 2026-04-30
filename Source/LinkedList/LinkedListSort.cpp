#include "../../Header/LinkedListSort.hpp"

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

ResidentNode *bubbleSort(LinkedList *myList, string field, int &comparisons)
{
    if (!myList->head)
        return myList->head;

    int itr = 0, len = myList->getSize();
    bool swapped;

    // Loop every node in the linked list
    while (itr < len - 1)
    {
        // Declare variabels to store the current and previous position of the node
        ResidentNode *curr = myList->head;
        ResidentNode *prev = nullptr;

        swapped = false;

        // Loop until the last element of the list
        while (curr->next != NULL)
        {
            // Declare a variable to store the next position of the node
            ResidentNode *next = curr->next;

            /*If the current value of the node is larger than the next node,
            then swap the values*/

            if (!compare(curr, next, field))
            {
                comparisons++;
                swapped = true;
                /*If the current position is the head, then
                  swap the position of the current node with the next node, and
                  modify the head pointer
                */
                if (curr == myList->head)
                {
                    curr->next = next->next;
                    next->next = curr;
                    prev = next;
                    myList->head = prev;
                }
                else
                {
                    /*
                    Else, keep track of the previous position,
                    then swap the position of the next node with the current node,
                    link the previous node to the next node, and move the previous node to next
                     */
                    curr->next = next->next;
                    next->next = curr;
                    prev->next = next;
                    prev = next;
                }

                // Continue the loop to compare with other nodes
                continue;
            }

            // If the next node has a larger value, move the previous position to current position, and current position to the next node
            prev = curr;
            curr = curr->next;
        }

        // Break the loop if all nodes are sorted
        if (!swapped)
        {

            break;
        }
        // Increment iteration
        itr++;
    }

    return myList->head;
}

ResidentNode *mergeSort(ResidentNode *head, string field, int &comparisons)
{
    if (!head || !head->next)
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

    ResidentNode *left = mergeSort(head, field, comparisons);
    ResidentNode *right = mergeSort(mid, field, comparisons);

    return merge(left, right, field, comparisons);
}

ResidentNode *merge(ResidentNode *left, ResidentNode *right, string field, int &comparisons)
{

    if (!left)
        return right;
    if (!right)
        return left;

    comparisons++;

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

ResidentNode *quickSort(ResidentNode *head, string field, int &comparisons)
{
    if (!head || !head->next)
        return head;

    ResidentNode *pivot = head;

    ResidentNode *less = nullptr;
    ResidentNode *equal = nullptr;
    ResidentNode *greater = nullptr;

    ResidentNode *curr = head;

    while (curr)
    {
        ResidentNode *next = curr->next;
        curr->next = nullptr;

        comparisons++;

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

        if (currVal < pivotVal)
        {
            curr->next = less;
            less = curr;
        }
        else if (currVal > pivotVal)
        {
            curr->next = greater;
            greater = curr;
        }
        else
        {
            curr->next = equal;
            equal = curr;
        }

        curr = next;
    }

    less = quickSort(less, field, comparisons);
    greater = quickSort(greater, field, comparisons);

    return concatenate(less, equal, greater);
}

ResidentNode *concatenate(ResidentNode *left, ResidentNode *middle, ResidentNode *right)
{
    ResidentNode *head = left;

    if (left)
    {
        ResidentNode *temp = left;
        while (temp->next)
            temp = temp->next;
        temp->next = middle;
    }
    else
    {
        head = middle;
    }

    if (middle)
    {
        ResidentNode *temp = middle;
        while (temp->next)
            temp = temp->next;
        temp->next = right;
    }
    else if (head)
    {
        ResidentNode *temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = right;
    }
    else
    {
        head = right;
    }

    return head;
}
