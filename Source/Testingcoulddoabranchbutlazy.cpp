#include "LinkedList.c++"
#include "Sort.cpp"
#include <chrono>

void printTest(ResidentNode *head, string algorithm, string field, int size)
{
    auto start = chrono::high_resolution_clock::now();

    if (algorithm == "MERGE")
        head = mergeSort(head, field);
    else if (algorithm == "INSERTION")
        head = insertionSort(head, field);

    auto end = chrono::high_resolution_clock::now();

    long long timeTaken = chrono::duration_cast<chrono::microseconds>(end - start).count();

    long long memory = sizeof(ResidentNode) * size;

    cout << "Algorithm: " << algorithm << endl;
    cout << "Field: " << field << endl;
    cout << "Time: " << timeTaken << " microseconds" << endl;
    cout << "Memory: " << memory << " bytes (estimated)" << endl;
}

int main()
{
    LinkedList list;
    list.PopulateList(&list, "Data/dataset1-cityA.csv");
    ResidentNode *head = list.head;
    printTest(head, "MERGE", "AGE", list.getSize());
    return 0;
}
