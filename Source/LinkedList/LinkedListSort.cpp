#include "../../Header/Sort.hpp"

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

ResidentNode *bubbleSort(ResidentNode *head, string field)
{
    if (!head)
        return head;

    bool swapped;
    ResidentNode *ptr;

    do
    {
        swapped = false;
        ptr = head;

        while (ptr->next != NULL)
        {
            if (!compare(ptr, ptr->next, field))
            {
                swap(ptr->Id, ptr->next->Id);
                swap(ptr->ModeOfTransport, ptr->next->ModeOfTransport);
                swap(ptr->Age, ptr->next->Age);
                swap(ptr->AverageDayPerMonth, ptr->next->AverageDayPerMonth);
                swap(ptr->DailyDistance, ptr->next->DailyDistance);
                swap(ptr->CarbonEmissionFactor, ptr->next->CarbonEmissionFactor);

                swapped = true;
            }
            ptr = ptr->next;
        }

    } while (swapped);

    return head;
}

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

ResidentNode *quickSort(ResidentNode *head, string field)
{
    if (!head || !head->next)
        return head;

    ResidentNode *pivot = head;

    ResidentNode *less = NULL, *equal = NULL, *greater = NULL;

    ResidentNode *curr = head;

    while (curr)
    {
        ResidentNode *next = curr->next;
        curr->next = NULL;

        if (compare(curr, pivot, field) && compare(pivot, curr, field))
        {
            curr->next = equal;
            equal = curr;
        }
        else if (compare(curr, pivot, field))
        {
            curr->next = less;
            less = curr;
        }
        else
        {
            curr->next = greater;
            greater = curr;
        }

        curr = next;
    }

    less = quickSort(less, field);
    greater = quickSort(greater, field);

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
