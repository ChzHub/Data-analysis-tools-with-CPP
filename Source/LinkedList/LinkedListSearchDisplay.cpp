#include "../../Header/LinkedListSearchDisplay.hpp"
#include "../../Header/LinkedListSearch.hpp"
#include "../../Header/LinkedListSort.hpp"
#include <iostream>
#include <string>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Display search menu and get user choice
int getSearchChoice()
{
    cout << "\n========================================\n";
    cout << "Search Menu:\n";
    cout << "1. Search by Age Group\n";
    cout << "2. Search by Mode of Transport\n";
    cout << "3. Search by Distance Threshold\n";
    cout << "4. Exit\n";
    cout << "Enter your choice (1-4): ";

    int choice;
    cin >> choice;

    return choice;
}

// Print search performance results
void printSearchResults(string title, int records, int comparisons, long long timeTaken, long long memory)
{
    cout << title << ": " << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << records << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << timeTaken << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << memory << " bytes" << endl;
    cout << endl;
}

// Get input based on selected search type
void getSearchCriteria(int choice, int &minAge, int &maxAge, string &mode, double &threshold, int &condition)
{
    switch (choice)
    {
        case 1:
            // Age range input
            cout << "Enter the min age: ";
            cin >> minAge;

            cout << "Enter the max age: ";
            cin >> maxAge;
            break;

        case 2:
            // Transport mode input
            cout << "Enter the mode of transportation: ";
            cin.ignore();
            getline(cin, mode);
            break;

        case 3:
            // Distance threshold input
            cout << "Enter the distance threshold (km): ";
            cin >> threshold;

            // Choose comparison direction
            char confirm;
            cout << "Search for distance greater than " << threshold << " km? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
            {
                condition = 1;
            }
            else if (confirm == 'n' || confirm == 'N')
            {
                condition = 2;
            }
            else
            {
                cout << "Invalid input.\n";
                return;
            }
            break;

        default:
            cout << "Invalid choice!\n";
            break;
    }
}

// Print search results table
void printSearchTable(LinkedList& list, string label)
{
    cout << "======================================================" << endl;
    cout << "Linear search results (" << label << "):\n";

    cout << left << setw(8)  << "Number" 
         << left << setw(8)  << "ID" 
         << left << setw(8)  << "Age" 
         << left << setw(25) << "Mode of Transport" 
         << left << setw(22) << "Daily Distance (km)" 
         << left << setw(30) << "Carbon Emission Factor" 
         << left << setw(18) << "Days Per Month" << endl;

    ResidentNode* curr = list.head;
    int count = 1;
    int displayed = 0;
    const int maxDisplay = 10;

    // Display only first 10 results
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

    // Show remaining count if list exceeds display limit
    if (curr)
    {
        int remaining = list.getSize() - maxDisplay;
        cout << "\n" << remaining << " records not displayed" << endl;
    }
}

void runSearch(LinkedList& list)
{
    int choice;

    do
    {
        cout << "\nSelect the search criterion:" << endl;
        cout << "1. Search by Age Group" << endl;
        cout << "2. Search by Mode of Transport" << endl;
        cout << "3. Search by Distance Threshold" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
        
        cin >> choice;

        if (choice >= 1 && choice <= 3)
        {
            runSearchResult(list, choice);
        }
        else if (choice != 4)
        {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    cout << "Exiting search..." << endl;
}

// Run selected search experiment
void runSearchResult(LinkedList& list, int choice)
{
    int minAge = 0, maxAge = 0;
    string mode;
    double threshold = 0;
    int condition = 0;

    getSearchCriteria(choice, minAge, maxAge, mode, threshold, condition);

    // Clone original list for fair comparison
    LinkedList unsortedList;
    list.clone(unsortedList);

    LinkedList sortedList;
    list.clone(sortedList);

    int sortComparisons = 0;
    string field;

    // Choose sorting field for sorted version
    if (choice == 1) 
        field = "AGE";
    else if (choice == 3) 
        field = "DISTANCE";
    else field = "AGE";

    // Sort list before searching
    sortedList.head = bubbleSort(sortedList.head, field, sortComparisons);

    sortedList.tail = sortedList.head;
    
    while (sortedList.tail && sortedList.tail->next)
        sortedList.tail = sortedList.tail->next;

    int comparisons;
    long long timeTaken;
    long long memory;

    switch (choice)
    {
        case 1:
        {
            cout << "Searching for ages between " << minAge << " and " << maxAge << "..." << endl << endl;

            cout << " ==================Experiment 1: Search by Age Group==================" << endl << endl;

            // Search unsorted list
            comparisons = 0;
            auto start = chrono::high_resolution_clock::now();
            LinkedList unsorted = searchAgeGroup(unsortedList.head, minAge, maxAge, comparisons);
            auto end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * unsorted.getSize();

            printSearchResults("Linear Search (Unsorted)", unsorted.getSize(), comparisons, timeTaken, memory);

            // Search sorted list
            comparisons = 0;
            start = chrono::high_resolution_clock::now();
            LinkedList sorted = searchAgeGroup(sortedList.head, minAge, maxAge, comparisons);
            end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * sorted.getSize();

            printSearchResults("Linear Search (Sorted)", sorted.getSize(), comparisons, timeTaken, memory);

            printSearchTable(unsorted, "unsorted");
            printSearchTable(sorted, "sorted");

            break;
        }

        case 2:
        {
            cout << "Searching for transport mode: " << mode << "..." << endl << endl;

            cout << " ==================Experiment 1: Search by Mode Of Transportation==================" << endl << endl;

            // Search unsorted list
            comparisons = 0;
            auto start = chrono::high_resolution_clock::now();
            LinkedList unsorted = searchTransport(unsortedList.head, mode, comparisons);
            auto end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * unsorted.getSize();

            printSearchResults("Linear Search (Unsorted)", unsorted.getSize(), comparisons, timeTaken, memory);

            // Search sorted list
            comparisons = 0;
            start = chrono::high_resolution_clock::now();
            LinkedList sorted = searchTransport(sortedList.head, mode, comparisons);
            end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * sorted.getSize();

            printSearchResults("Linear Search (Sorted)", sorted.getSize(), comparisons, timeTaken, memory);

            printSearchTable(unsorted, "unsorted");
            printSearchTable(sorted, "sorted");

            break;
        }

        case 3:
        {
            if (condition == 1)
                cout << "Searching for distances greater than " << threshold << " km...\n";
            else
                cout << "Searching for distances less than " << threshold << " km...\n";

            cout << " ==================Experiment 1: Search by Distance Threshold==================" << endl << endl;

            // Search unsorted list
            comparisons = 0;
            auto start = chrono::high_resolution_clock::now();
            LinkedList unsorted = searchDistance(unsortedList.head, threshold, condition, comparisons);
            auto end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * unsorted.getSize();

            printSearchResults("Linear Search (Unsorted)", unsorted.getSize(), comparisons, timeTaken, memory);

            // Search sorted list
            comparisons = 0;
            start = chrono::high_resolution_clock::now();
            LinkedList sorted = searchDistance(sortedList.head, threshold, condition, comparisons);
            end = chrono::high_resolution_clock::now();

            timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
            memory = sizeof(ResidentNode) * sorted.getSize();

            printSearchResults("Linear Search (Sorted)", sorted.getSize(), comparisons, timeTaken, memory);

            printSearchTable(unsorted, "unsorted");
            printSearchTable(sorted, "sorted");

            break;
        }
    }


}



