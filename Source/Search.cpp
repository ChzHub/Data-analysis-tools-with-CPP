#include "LinkedList.c++"

// Array Linear Search for filtering age group (sorted array)
void linearSearchForAgeGroup(Resident arr[], int size, int startValue, int endValue)
{

    // Loop each values in the array
    for (int i = 0; i < size; i++)
    {

        // If the current value is bigger than end value, exit the loop
        if (arr[i].Age > endValue)
        {
            break;
        }

        // If the current age is between the fitered values, print it out
        if (arr[i].Age >= startValue && arr[i].Age <= endValue)
        {
            cout << arr[i].Id << ": " << arr[i].Age << endl;
        }
    }
}

// Array Binary Search for filtering age group (sorted array)
void binarySearchForAgeGroup(Resident arr[], int size, int startValue, int endValue)
{

    // Step 1: Get the first occurrence
    int index = binarySearch(arr, size, startValue);

    // If index is not found, then return with error message
    if (index == -1)
    {
        cout << "Age not found";
        return;
    }

    // Step 2: Start from that index and print
    for (int i = index; i < size; i++)
    {

        // Step 3: If the current age is less than the end value, print it out
        if (arr[i].Age <= endValue)
        {
            cout << arr[i].Id << ": " << arr[i].Age << endl;
        }
    }
}

int binarySearch(Resident arr[], int size, int startValue)
{
    // Declare left variable to store first index in the array
    int left = 0;
    int right = size - 1; // Right variable to store the last index

    while (left <= left)
    {

        // Get mid variable
        int mid = left + ((right - left) / 2); // Formula to prevent int overflow

        if (arr[mid].Age == startValue)
        {
            return mid;
        }
        else if (arr[mid].Age > startValue)
        {
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }

    return -1;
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