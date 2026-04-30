#include "../../Header/LinkedListSortDisplay.hpp"
#include "../../Header/LinkedListSort.hpp"

#include <chrono>
#include <iostream>
#include <iomanip>

using namespace std;

int getSortMenuChoice()
{
    int choice;
    cout << "========================================\n";
    cout << "Sort Menu:\n";
    cout << "1. Sort by age\n";
    cout << "2. Sort by daily distance\n";
    cout << "3. Sort by carbon emission factor\n";
    cout << "4. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;
    return choice;
}

void printSortResults(string algorithm, int comparisons, long long timeTaken, long long memory)
{
    cout << algorithm << ": " << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << timeTaken << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << memory << " bytes" << endl;
    cout << endl;
}

void runSortResults(LinkedList &list, string field)
{
    int comparisons = 0;
    long long timeTaken = 0;
    long long memory = sizeof(ResidentNode) * list.getSize();

    LinkedList *temp = new LinkedList();
    ResidentNode *headCopy;

    // Bubble Sort
    temp = list.clone();
    comparisons = 0;
    auto start = chrono::high_resolution_clock::now();
    headCopy = bubbleSort(temp, field, comparisons);
    auto end = chrono::high_resolution_clock::now();
    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printSortResults("Bubble Sort", comparisons, timeTaken, memory);

    // Merge Sort
    temp = list.clone();
    headCopy = temp->head;
    comparisons = 0;
    start = chrono::high_resolution_clock::now();
    headCopy = mergeSort(headCopy, field, comparisons);
    end = chrono::high_resolution_clock::now();
    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printSortResults("Merge Sort", comparisons, timeTaken, memory);

    // Quick Sort
    temp = list.clone();

    headCopy = temp->head;
    comparisons = 0;
    start = chrono::high_resolution_clock::now();
    temp->head = quickSort(headCopy, field, comparisons);
    end = chrono::high_resolution_clock::now();
    timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printSortResults("Quick Sort", comparisons, timeTaken, memory);
}

int main()
{
    LinkedList myList;

    importCSV(&myList, "../Data/dataset1-cityA.csv");

    runSortResults(myList, "AGE");
}