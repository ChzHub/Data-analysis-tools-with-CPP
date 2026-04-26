#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include "LinkedList.c++"
using namespace std;
using namespace std::chrono;

struct ResidentArr
{
public:
    string Id, ModeOfTransport;
    int Age, AverageDayPerMonth;
    double DailyDistance, CarbonEmissionFactor;
};

ResidentArr createResidentObj(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
{
    ResidentArr newObj = ResidentArr();
    newObj.Id = Id;
    newObj.ModeOfTransport = ModeOfTransport;
    newObj.Age = Age;
    newObj.AverageDayPerMonth = AverageDayPerMonth;
    newObj.DailyDistance = DailyDistance;
    newObj.CarbonEmissionFactor = CarbonEmissionFactor;

    return newObj;
}

void populateList(ResidentArr arr[], string filePath, int *count)
{
    ifstream file(filePath);

    string line, header;

    // Initialise currNum with count value
    int currNum = *count;

    // Remove the header
    getline(file, header);

    while (getline(file, line))
    {
        istringstream stream(line);
        char delimiter = ',';
        string Id, ModeOfTransport, placeholder;
        int Age, AverageDayPerMonth;
        double DailyDistance, CarbonEmissionFactor;

        // Get name
        getline(stream, Id, delimiter);

        // Get age
        getline(stream, placeholder, delimiter);
        Age = stoi(placeholder);

        // Get MOT
        getline(stream, ModeOfTransport, delimiter);

        // Get daily distance
        getline(stream, placeholder, delimiter);
        DailyDistance = stod(placeholder);

        // Get CEF
        getline(stream, placeholder, delimiter);
        CarbonEmissionFactor = stod(placeholder);

        // Get AvgDay
        getline(stream, placeholder, delimiter);
        AverageDayPerMonth = stoi(placeholder);

        arr[currNum] = createResidentObj(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
        currNum++;
    }

    // Modify count value to last incremented value
    *count = currNum;
}

void displayList(ResidentArr arr[], int size)
{
    // Loop through each element and print it out (Could be replaced by for each loop)
    for (int i = 0; i < size; i++)
    {
        cout << arr[i].Id << ": " << arr[i].Age << endl;
    }
}

// this is the bubble sort
void bubbleSort(ResidentArr arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j].Age > arr[j + 1].Age)
            {
                ResidentArr temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

// Array Linear Search for filtering age group (sorted array)
void unsortedLinearSearchForAgeGroup(ResidentArr arr[], int size, int startValue, int endValue)
{

    if (startValue > endValue)
    {
        cout << "Start cannot be less than end value";
        return;
    }

    // Loop each values in the array
    for (int i = 0; i < size; i++)
    {

        // If the current age is between the fitered values, print it out
        if (arr[i].Age >= startValue && arr[i].Age <= endValue)
        {
            cout << arr[i].Id << ": " << arr[i].Age << endl;
        }
    }
}

// Array Linear Search for filtering age group (sorted array)
void linearSearchForAgeGroup(ResidentArr arr[], int size, int startValue, int endValue)
{

    if (startValue > endValue)
    {
        cout << "Start cannot be less than end value";
        return;
    }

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

int binarySearch(ResidentArr arr[], int size, int startValue)
{
    // Declare left variable to store first index in the array
    int left = 0;
    int right = size - 1; // Right variable to store the last index
    int lastIndex = -1;

    while (left <= right)
    {

        // Get mid variable
        int mid = left + ((right - left) / 2); // Formula to prevent int overflow

        if (arr[mid].Age == startValue)
        {
            lastIndex = mid;
            right = mid - 1; // Move further to front to check for same value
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

    if (lastIndex != -1)
    {
        return lastIndex;
    }

    return left;
}

// Array Binary Search for filtering age group (sorted array)
void binarySearchForAgeGroup(ResidentArr arr[], int size, int startValue, int endValue)
{

    if (startValue > endValue)
    {
        cout << "Start cannot be less than end value";
        return;
    }

    // Step 1: Get the first occurrence
    int index = binarySearch(arr, size, startValue); // O(log n)

    // If index is not found, then return with error message
    if (index == -1)
    {
        cout << "Age not found";
        return;
    }

    // Step 2: Start from that index and print
    for (int i = index; i < size; i++) // O(n)
    {

        if (arr[i].Age > endValue)
        {
            break;
        }

        // Step 3: If the current age is less than the end value, print it out
        if (arr[i].Age <= endValue)
        {
            cout << arr[i].Id << ": " << arr[i].Age << endl;
        }
    }
}

int main()
{
    ResidentArr arr[1300];

    // Initialise count to keep track of size
    int count = 0;

    // Import first csv
    populateList(arr, "Data/dataset1-cityA.csv", &count);

    // Import second csv
    populateList(arr, "Data/dataset2-cityB.csv", &count);

    // Import third csv
    populateList(arr, "Data/dataset3-cityC.csv", &count);

    // Print the list
    displayList(arr, count);

    int startVal = 30;
    int endVal = 50;

    //===================    Unsorted Linear array vs Sorted Linear array          ===================================

    // Unsorted linear search
    auto unsortedStart = steady_clock::now();

    cout << endl
         << "Unsorted Linear Array: " << endl; // Linear Search
    unsortedLinearSearchForAgeGroup(arr, count, startVal, endVal);

    // End time
    auto unsortedEnd = steady_clock::now();
    auto unsortedDuration = duration_cast<microseconds>(unsortedEnd - unsortedStart);

    // Sort the array
    bubbleSort(arr, count);

    // Sorted linear search in array
    auto sortedStart = steady_clock::now();

    cout << endl
         << "Linear Search: " << endl; // Linear Search
    linearSearchForAgeGroup(arr, count, startVal, endVal);

    // End time
    auto sortedEnd = steady_clock::now();
    auto sortedDuration = duration_cast<microseconds>(sortedEnd - sortedStart);

    cout << endl
         << "Time elapsed for unsorted linear search: " << unsortedDuration.count();

    cout << endl
         << "Time elapsed for sorted linear search: " << sortedDuration.count();

    //====================     Sorted - Linear vs Binary          ===================================
    // LINEAR SEARCH
    //  Start record time
    //  Search feature example
    // auto start = steady_clock::now();

    // cout << endl
    //      << "Linear Search: " << endl; // Linear Search
    // linearSearchForAgeGroup(arr, count, startVal, endVal);

    // // End time
    // auto end = steady_clock::now();
    // auto duration = duration_cast<microseconds>(end - start);

    // // BINARY SEARCH
    // //  Start record time
    // auto start2 = steady_clock::now();
    // cout << endl
    //      << "Binary Search: " << endl; // Binary Search
    // binarySearchForAgeGroup(arr, count, startVal, endVal);

    // // End time
    // auto end2 = steady_clock::now();
    // auto duration2 = duration_cast<microseconds>(end2 - start2);

    // cout << endl
    //      << "Time elapsed for linear search: " << duration.count();

    // cout << endl
    //      << "Time elapsed for binary search: " << duration2.count();

    //====================     Sorted - Linear vs Sorted LinkedList          ===================================

    LinkedList *myList = new LinkedList();
    myList->PopulateList(myList, "Data/dataset1-cityA.csv");
    myList->PopulateList(myList, "Data/dataset2-cityB.csv");
    myList->PopulateList(myList, "Data/dataset3-cityc.csv");

    // Sort the list
    myList->BubbleSort();
}