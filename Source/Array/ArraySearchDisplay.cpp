#include "../../Header/Resident.hpp"

void runSearchExperiments(Resident data[], int size)
{
    cout << "\n";
    cout << "Search Experiment Report - Unsorted Arrays vs Sorted Arrays" << endl;
    cout << "\n";

    cout << "\nData Size: " << size << " records" << endl;
    cout << "Size of each record: " << sizeof(Resident) << " byte" << endl;
    cout << "Total memory usage: " << (sizeof(Resident) * size) / 1024.0 << " KB" << endl;

    // Create a sorted copy
    Resident *sortedByAge = copyArray(data, size);
    Resident *sortedByTransport = copyArray(data, size);
    Resident *sortedByDistance = copyArray(data, size);

    cout << "\nSorting data in place (for binary search)..." << endl;

    mergeSort(sortedByAge, 0, size - 1, 1);       //'1' - compare function 1 - age
    mergeSort(sortedByTransport, 0, size - 1, 4); //'4' - compare function 4 - modeOfTransport
    mergeSort(sortedByDistance, 0, size - 1, 2);  //'2' - compare function 2 - dailyDistance

    cout << "Sorting completed!\n"
         << endl;

    bool continueSearch = true;
    while (continueSearch)
    {
        cout << "\n=========================================================" << endl;
        cout << "Search Menu:" << endl;
        cout << "1. Search by age range" << endl;
        cout << "2. Search by mode of transportation" << endl;
        cout << "3. Search by distance threshold" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int searchNum;
        cin >> searchNum;

        switch (searchNum)
        {
        case 1:
            SearchAgeRang(data, sortedByAge, size);
            break;
        case 2:
            SearchMode(data, sortedByTransport, size);
            break;
        case 3:
            SearchDistance(data, sortedByDistance, size);
            break;
        case 4:
            cout << "Exiting search menu..." << endl;
            continueSearch = false;
            break;
        default:
            cout << "\nInvalid choice! Please enter 1, 2, 3, or 4." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            break;
        }
    }

    // Clean up and sort the array
    delete[] sortedByAge;
    delete[] sortedByTransport;
    delete[] sortedByDistance;
}

// Function to search by Age Range
void SearchAgeRang(Resident *array, Resident *temp, int size)
{
    // Declare variables
    string title = "Experiment 1: Search by age group";
    int minAge = 0, maxAge = 0;
    bool validInput = false;

    // Prompt user for age range input
    while (!validInput)
    {
        cout << "Enter the min age: ";
        cin >> minAge; // Prompt for min value

        // Validate user input
        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue; // Re-enter
        }

        cout << "Enter the max age: ";
        cin >> maxAge; // Prompt for max value

        // Validate user input
        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue; // Re-enter
        }

        // Display error message for invalid inputs
        if (minAge < 0 || maxAge < 0)
        {
            cout << "Age cannot be negative! Please try again." << endl;
            continue;
        }

        if (minAge > maxAge)
        {
            cout << "Min age cannot be greater than max age! Please try again." << endl;
            continue;
        }

        validInput = true;
    }

    cout << "\nSearching for ages between " << minAge << " and " << maxAge << "..." << endl;

    // Perform linear and binary search, then store the result
    AttributeResult linearAge = linearSearchByAge(array, size, minAge, maxAge);
    AttributeResult binaryAge = binarySearchByAge(temp, size, minAge, maxAge);

    // Print the performance result
    printSearchAttributeResult(title, linearAge, binaryAge);

    // Display searched result
    printSearchResult(linearAge, array, "Linear search results (Unsorted):");
    printSearchResult(binaryAge, temp, "Binary search results (Sorted):");
}

// Function to search by mode of transportation
void SearchMode(Resident *array, Resident *temp, int size)
{
    string title = "Experiment 2: Search by mode of transportation";
    string mode;
    do
    {
        cout << "Enter the mode of transportation: " << endl;

        cin.ignore(10000, '\n');
        getline(cin, mode);
        if (mode.empty())
        {
            cout << "Invalid input!" << endl;
        }
    } while (mode.empty());

    AttributeResult linearTransportUnsort = linearSearchByMode(array, size, mode);
    AttributeResult binaryTransport = binarySearchByMode(temp, size, mode);

    printSearchAttributeResult(title, linearTransportUnsort, binaryTransport);

    printSearchResult(linearTransportUnsort, array, "Linear search results (Unsorted):");
    printSearchResult(binaryTransport, temp, "Binary search results:");
}

// Function to search by distance
void SearchDistance(Resident *array, Resident *temp, int size)
{
    string title = "Experiment 3: Search by distance threshold";
    double threshold = 0.0000;
    string confirm;
    bool isGreater = true;
    bool validInput = false;

    while (!validInput)
    {
        cout << "Enter the distance threshold(km): " << endl;
        cin >> threshold;

        if (cin.fail() || threshold < 0)
        {
            cout << "Invalid input!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cout << "Search for distance greater than " << threshold << " km? (y/n): ";
        cin >> confirm;
        if (confirm == "y" || confirm == "Y")
        {
            isGreater = true;
            validInput = true;
        }
        else if (confirm == "n" || confirm == "N")
        {
            isGreater = false;
            validInput = true;
        }
        else
        {
            cout << "\nInvalid input! Please enter 'y' or 'n'." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    AttributeResult linearDistanceUnsort = linearSearchByDistance(array, size, threshold, isGreater);
    AttributeResult binaryDistance = binarySearchByDistance(temp, size, threshold, isGreater);
    printSearchAttributeResult(title, linearDistanceUnsort, binaryDistance);

    printSearchResult(linearDistanceUnsort, array, "Linear search results (unsort):");
    printSearchResult(binaryDistance, temp, "Binary search results:");
}

// Function to print the result summary from the experiment
void printSearchAttributeResult(const string title, const AttributeResult &linearResultUnsort, const AttributeResult &binaryResult)
{
    cout << "\n ================== " << title << " [Array] ================== " << endl;
    cout << endl;

    cout << " Linear Search (Unsorted): " << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << linearResultUnsort.count << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << linearResultUnsort.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << linearResultUnsort.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << linearResultUnsort.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << " Binary Search (Sorted):" << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << binaryResult.count << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << binaryResult.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << binaryResult.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << binaryResult.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << "===========================================================================" << endl;
}

// Function to print first 10 results of the dataset
void printSearchResult(const AttributeResult &result, Resident array[], const string &title)
{
    cout << "\n"
         << title << endl;
    cout << endl;

    if (result.count == 0)
    {
        return;
    }

    cout << "Number    ID     Age    Mode of Transport      Daily of Distance(km)  Carbon Emission Factor    Days Per Month    " << endl;

    int displayCount = (result.count < 10) ? result.count : 10;
    for (int i = 0; i < displayCount; i++)
    {
        int idx = result.indices[i];
        cout << " " << setw(3) << (i + 1)
             << setw(9) << array[idx].Id
             << setw(7) << array[idx].Age
             << setw(15) << array[idx].ModeOfTransport
             << setw(25) << fixed << setprecision(2) << array[idx].DailyDistance
             << setw(24) << fixed << setprecision(4) << array[idx].CarbonEmissionFactor
             << setw(20) << array[idx].AverageDayPerMonth << endl;
    }

    if (result.count > 10)
    {
        cout << (result.count - 10) << " Record not displayed" << endl;
    }
}
