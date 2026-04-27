#include "Search.hpp"

ResidentNode *linear(ResidentNode *head, int key)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->Age == key)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int linear(int arr[], int n, int key)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == key)
        {
            return i;
        }
    }
    return -1;
}

int binary(int arr[], int left, int right, int key)
{
    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] == key)
            return mid;

        if (arr[mid] < key)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

ResidentNode *interpolation(ResidentNode *head, int key)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->Age == key)
        {
            return curr;
        }
        curr = curr->next;
    }

    return NULL;
}

int interpolation(int arr[], int n, int key)
{
    int low = 0;
    int high = n - 1;

    while (low <= high && key >= arr[low] && key <= arr[high])
    {
        if (arr[high] == arr[low])
        {
            if (arr[low] == key)
                return low;
            return -1;
        }

        int pos = low +
                  ((double)(high - low) / (arr[high] - arr[low])) *
                      (key - arr[low]);

        if (arr[pos] == key)
            return pos;

        if (arr[pos] < key)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}
