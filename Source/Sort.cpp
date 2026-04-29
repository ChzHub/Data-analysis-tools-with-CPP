#include "Sort.hpp"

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

void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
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

// this is merge
void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = new int[n1];
    int *R = new int[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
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

void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
