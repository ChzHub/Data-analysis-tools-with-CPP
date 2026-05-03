#include "../../Header/LinkedListSortDisplay.hpp"
#include "../../Header/LinkedListSort.hpp"
#include <chrono>
#include <iostream>
#include <iomanip>

using namespace std;

// Display sort menu and get user choice
int getSortChoice()
{
    int choice;
    while (true)
    {
        cout << "========================================\n";
        cout << "Sort Menu:\n";
        cout << "1. Sort by age\n";
        cout << "2. Sort by daily distance\n";
        cout << "3. Sort by carbon emission factor\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n\n";
            continue;
        }

        if (choice < 1 || choice > 4)
        {
            cout << "Invalid choice. Please select between 1 and 4.\n\n";
            continue;
        }
        return choice;
    }
}

// Print performance results of sorting algorithms
void printSortResults(string algorithm, int comparisons, long long timeTaken, long long memory)
{
    cout << algorithm << ": " << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << timeTaken << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << memory << " bytes" << endl;
    cout << endl;
}

// Print table sorted results
void printSortedTable(LinkedList &list)
{
    cout << "======================================================" << endl;
    cout << left << setw(8) << "Number"
         << left << setw(8) << "ID"
         << left << setw(8) << "Age"
         << left << setw(25) << "Mode of Transport"
         << left << setw(22) << "Daily Distance (km)"
         << left << setw(30) << "Carbon Emission Factor"
         << left << setw(18) << "Days Per Month" << endl;

    ResidentNode *curr = list.head;
    int count = 1;
    int displayed = 0;
    const int maxDisplay = 10;

    // Print only first 10 records
    while (curr && displayed < maxDisplay)
    {
        cout << "  "
             << left << setw(5) << count
             << left << setw(9) << curr->Id
             << left << setw(15) << curr->Age
             << left << setw(22) << curr->ModeOfTransport
             << left << setw(24) << fixed << setprecision(2) << curr->DailyDistance
             << left << setw(28) << fixed << setprecision(4) << curr->CarbonEmissionFactor
             << left << setw(20) << curr->AverageDayPerMonth << endl;

        curr = curr->next;
        count++;
        displayed++;
    }

    // Show remaining count if list is larger than display limit
    if (curr)
    {
        int remaining = list.getSize() - maxDisplay;
        cout << "\n"
             << remaining << " records not displayed" << endl;
    }
}

// Run sorting experiments
void runSortResults(LinkedList &list, string field)
{
    int comparisons = 0;
    long long timeTaken = 0;
    long long memory = sizeof(ResidentNode) * list.getSize();
    int depth = 0;
    int maxDepth = 0;

    // Print experiment header based on field
    if (field == "AGE")
    {
        cout << endl
             << "==================Experiment 1: Sorting by Age==================" << endl
             << endl;
    }
    else if (field == "DISTANCE")
    {
        cout << endl
             << "==================Experiment 2: Sorting by Daily Distance==================" << endl
             << endl;
    }
    else if (field == "CARBON")
    {
        cout << endl
             << "==================Experiment 3: Sorting by Carbon Emission Factor==================" << endl
             << endl;
    }

    // Bubble Sort
    LinkedList temp1;
    list.clone(temp1);

    comparisons = 0;
    auto start = chrono::high_resolution_clock::now();
    temp1.head = bubbleSort(temp1.head, field, comparisons);
    temp1.tail = temp1.head;

    while (temp1.tail && temp1.tail->next)
    {
        temp1.tail = temp1.tail->next;
    }

    auto end = chrono::high_resolution_clock::now();
    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    memory = sizeof(bool) + sizeof(ResidentNode *) * 4;
    printSortResults("Bubble Sort", comparisons, timeTaken, memory);

    // Merge Sort
    LinkedList temp2;
    list.clone(temp2);

    comparisons = 0;
    depth = 0;
    maxDepth = 0;
    start = chrono::high_resolution_clock::now();
    temp2.head = mergeSort(temp2.head, field, comparisons, depth, maxDepth);

    temp2.tail = temp2.head;

    while (temp2.tail && temp2.tail->next)
    {
        temp2.tail = temp2.tail->next;
    }

    end = chrono::high_resolution_clock::now();
    memory = maxDepth * sizeof(ResidentNode *) * 5;

    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printSortResults("Merge Sort", comparisons, timeTaken, memory);

    // Quick Sort
    LinkedList temp3;
    list.clone(temp3);

    comparisons = 0;
    depth = 0;
    maxDepth = 0;

    start = chrono::high_resolution_clock::now();
    temp3.head = quickSort(temp3.head, field, comparisons, depth, maxDepth);

    temp3.tail = temp3.head;

    while (temp3.tail && temp3.tail->next)
    {
        temp3.tail = temp3.tail->next;
    }

    end = chrono::high_resolution_clock::now();
    memory = maxDepth * sizeof(ResidentNode *) * 7;

    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printSortResults("Quick Sort", comparisons, timeTaken, memory);

    // Print sorted table
    printSortedTable(temp3);
}
