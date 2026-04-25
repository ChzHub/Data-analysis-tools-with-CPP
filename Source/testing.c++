#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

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
void linearSearchForAgeGroup(ResidentArr arr[], int size, int startValue, int endValue)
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

int binarySearch(ResidentArr arr[], int size, int startValue)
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

// Array Binary Search for filtering age group (sorted array)
void binarySearchForAgeGroup(ResidentArr arr[], int size, int startValue, int endValue)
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

int main()
{
    ResidentArr arr[500];

    // Initialise count to keep track of size
    int count = 0;

    // Import first csv
    populateList(arr, "Data/dataset1-cityA.csv", &count);

    // Import second csv
    populateList(arr, "Data/dataset2-cityB.csv", &count);

    // Import third csv
    populateList(arr, "Data/dataset3-cityC.csv", &count);

    // Sort the array
    bubbleSort(arr, count);

    // Print the list
    displayList(arr, count);

    // Search feature example
    cout << endl
         << "Linear Search: " << endl; // Linear Search
    linearSearchForAgeGroup(arr, count, 40, 45);

    cout << endl
         << "Binary Search: " << endl; // Binary Search
    binarySearchForAgeGroup(arr, count, 40, 45);
}