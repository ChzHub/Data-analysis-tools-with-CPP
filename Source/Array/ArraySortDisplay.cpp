#include "../../Header/Resident.hpp"

// Function to run sorting experiments
void runSortingExperiments(Resident data[], int size)
{
    // Display current dataset summary
    cout << "\n";
    cout << "Sorting Experiment Report - Bubble, Merge and Quick" << endl;
    cout << "\n";

    cout << "\nData Size: " << size << " records" << endl;
    cout << "Size of each record: " << sizeof(Resident) << " byte" << endl;
    cout << "Total memory usage: " << (sizeof(Resident) * size) / 1024.0 << " KB" << endl;

    // Create temporary arrays to prevent affecting the original dataset
    Resident *bubbleTemp = copyArray(data, size);
    Resident *mergeTemp = copyArray(data, size);
    Resident *quickTemp = copyArray(data, size);

    // Loop as long as continueSort is true
    bool continueSort = true;
    while (continueSort)
    {
        // Display Menu to prompt user's input in selecting sorting criteria
        cout << "\n========================================" << endl;
        cout << "Sort Menu:" << endl;
        cout << "1. Sort by age" << endl;
        cout << "2. Sort by daily distance" << endl;
        cout << "3. Sort by carbon emission factor" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int searchNum;
        cin >> searchNum; // Get user input

        switch (searchNum) // Switch experiment case based on user input
        {
        case 1: // Age
            SortingSelect(bubbleTemp, mergeTemp, quickTemp, size, 1, "Experiment 1: Sorting by age");
            break;
        case 2: // Distance
            SortingSelect(bubbleTemp, mergeTemp, quickTemp, size, 2, "Experiment 2: Sorting by Daily Distance");
            break;
        case 3: // Carbon Emission Factor
            SortingSelect(bubbleTemp, mergeTemp, quickTemp, size, 3, "Experiment 3: Sorting by Carbon Emission Factor");
            break;
        case 4:
            cout << "Exiting search menu..." << endl;
            continueSort = false;
            break;
        default:
            cout << "Invalid choice! Please enter 1, 2, 3, or 4." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            break;
        }
    }

    // Delete the temporary arrays to free memory
    delete[] bubbleTemp;
    delete[] mergeTemp;
    delete[] quickTemp;
}

// Function to print the result summary from the experiment
void printSortingAttributeResult(const string title, const AttributeResult &bubbleResult, const AttributeResult &mergeResult, const AttributeResult &quickResult)
{
    cout << "\n ================== " << title << " [Array] ================== " << endl;
    cout << endl;

    cout << " Bubble Sort: " << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << bubbleResult.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << bubbleResult.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << bubbleResult.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << " Merge Sort:" << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << mergeResult.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << mergeResult.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << mergeResult.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << " Quick Sort:" << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << quickResult.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << quickResult.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << quickResult.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << "===========================================================================" << endl;
}

// Function to group other related functions for the sorting experiment
void SortingSelect(Resident *bubbleTemp, Resident *mergeTemp, Resident *quickTemp, int size, int sortField, string title)
{

    // Run sorting algorithm and get the result
    AttributeResult bubbleResult = BubbleResult(bubbleTemp, size, sortField);
    AttributeResult mergeResult = MergeResult(mergeTemp, 0, size - 1, sortField);
    AttributeResult quickResult = QuickResult(quickTemp, 0, size - 1, sortField);

    // Print the result
    printSortingAttributeResult(title, bubbleResult, mergeResult, quickResult);

    // Print the sorted dataset
    printSortResult(bubbleResult, bubbleTemp);
}

void printSortResult(const AttributeResult &result, Resident array[])
{
    cout << endl;

    if (result.count == 0)
    {
        return;
    }

    cout << "Number    ID     Age    Mode od Transport      Daily of Distence(km)  Carbon Emission Factor    Days Per Month    " << endl;

    int displayCount = (result.count < 10) ? result.count : 10;
    for (int i = 0; i < displayCount; i++)
    {
        cout << " " << setw(3) << (i + 1)
             << setw(9) << array[i].Id
             << setw(7) << array[i].Age
             << setw(15) << array[i].ModeOfTransport
             << setw(25) << fixed << setprecision(2) << array[i].DailyDistance
             << setw(24) << fixed << setprecision(4) << array[i].CarbonEmissionFactor
             << setw(20) << array[i].AverageDayPerMonth << endl;
    }

    if (result.count > 10)
    {
        cout << (result.count - 10) << " record not display" << endl;
    }
}