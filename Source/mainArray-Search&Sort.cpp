#include "Resident.h"




void SearchAgeRang(Resident* array, Resident* temp, int size) {
    string title = "Experiment 1: Search by age group";
    int minAge = 0, maxAge = 0;
    bool validInput = false;

    while (!validInput) {
        cout << "Enter the min age: ";
        cin >> minAge;

        if (cin.fail()) {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue; //Re-enter
        }

        cout << "Enter the max age: ";
        cin >> maxAge;

        if (cin.fail()) {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;  //Re-enter
        }

        if (minAge < 0 || maxAge < 0) {
            cout << "Age cannot be negative! Please try again." << endl;
            continue;
        }

        if (minAge > maxAge) {
            cout << "Min age cannot be greater than max age! Please try again." << endl;
            continue;
        }

        validInput = true;  
    }

    cout << "\nSearching for ages between " << minAge << " and " << maxAge << "..." << endl;

    AttributeResult linearAgeUnsort = linearSearchByAge(array, size, minAge, maxAge);
    AttributeResult linearAgeSort = linearSearchByAge(temp, size, minAge, maxAge);
    AttributeResult binaryAge = binarySearchByAge(temp, size, minAge, maxAge);

    printSearchAttributeResult(title, linearAgeUnsort, linearAgeSort,binaryAge);


    printSearchResult(linearAgeUnsort, array, "Linear search results (unsort):");
    printSearchResult(linearAgeSort, temp, "Linear search results (sort):");
    printSearchResult(binaryAge, temp, "Binary search results :");
}
void SearchMode(Resident* array, Resident* temp, int size) {
    string title = "Experiment 2: Search by mode of transportation";
    string mode;
    do {
        cout << "Enter the mode of transportation: " << endl;

        cin.ignore(10000, '\n');
        getline(cin, mode);
        if (mode.empty()){
            cout << "Invalid input!" << endl;
        }
    } while (mode.empty());

    AttributeResult linearTransportUnsort = linearSearchByMode(array, size, mode);
    AttributeResult linearTransportSort = linearSearchByMode(array, size, mode);
    AttributeResult binaryTransport = binarySearchByMode(temp, size, mode);

    printSearchAttributeResult(title, linearTransportUnsort, linearTransportSort, binaryTransport);

    printSearchResult(linearTransportUnsort, array, "Linear search results (sort):");
    printSearchResult(linearTransportSort, temp, "Linear search results (sort):");
    printSearchResult(binaryTransport, temp, "Binary search results:");
}
void SearchDistance(Resident* array, Resident* temp, int size) {
    string title = "Experiment 3: Search by distance threshold";
    double threshold = 0.0000;
    string confirm;
    bool isGreater = true;
    bool validInput = false;

    while(!validInput) {
        cout << "Enter the distance threshold(km): " << endl;
        cin >> threshold;

        if (cin.fail() || threshold < 0) {
            cout << "Invalid input!" << endl;
            cin.clear();
            cin.ignore(10000,'\n');
            continue;
        }

        cout << "Search for distance greater than " << threshold << " km? (y/n): ";
        cin >> confirm;
        if (confirm == "y" || confirm == "Y") {
            isGreater = true;
            validInput = true;
        }
        else if (confirm == "n" || confirm == "N") {
            isGreater = false;
            validInput = true;
        }
        else {
            cout << "\nInvalid input! Please enter 'y' or 'n'." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }

    }

    AttributeResult linearDistanceUnsort = linearSearchByDistance(array, size, threshold, isGreater);
    AttributeResult linearDistanceSort = linearSearchByDistance(array, size, threshold, isGreater);
    AttributeResult binaryDistance = binarySearchByDistance(temp, size, threshold, isGreater);
    printSearchAttributeResult(title, linearDistanceUnsort, linearDistanceSort, binaryDistance);

    printSearchResult(linearDistanceUnsort, array, "Linear search results (unsort):");
    printSearchResult(linearDistanceSort, temp, "Linear search results (sort):");
    printSearchResult(binaryDistance, temp, "Binary search results:");
}

void runSearchExperiments(Resident data[], int size) {
    cout << "\n";
    cout << "Search Experiment Report - Arrays vs Sorted Arrays" << endl;
    cout << "\n";

    cout << "\nData Size: " << size << " records" << endl;
    cout << "Size of each record: " << sizeof(Resident) << " byte" << endl;
    cout << "Total memory usage: " << (sizeof(Resident) * size) / 1024.0 << " KB" << endl;

    // Create a sorted copy
    Resident* sortedByAge = copyArray(data, size);
    Resident* sortedByTransport = copyArray(data, size);
    Resident* sortedByDistance = copyArray(data, size);

    cout << "\nSorting data in place (for binary search)..." << endl;

    quickSort(sortedByAge, 0, size - 1, 1);   //'1' - compare function 1 - age
    quickSort(sortedByTransport, 0, size - 1, 4); //'4' - compare function 4 - modeOfTransport
    quickSort(sortedByDistance, 0, size - 1, 2);  //'2' - compare function 2 - dailyDistance

    cout << "Sorting completed!\n" << endl;

    bool continueSearch = true;
    while (continueSearch) {
        cout << "\n========================================" << endl;
        cout << "Search Menu:" << endl;
        cout << "1. Search by age range" << endl;
        cout << "2. Search by mode of transportation" << endl;
        cout << "3. Search by distance threshold" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int searchNum;
        cin >> searchNum;

        switch (searchNum) {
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

void runSortingExperiments(Resident data[], int size) {
    cout << "\n";
    cout << "Sorting Experiment Report - Bubble, Merge and Quick" << endl;
    cout << "\n";

    cout << "\nData Size: " << size << " records" << endl;
    cout << "Size of each record: " << sizeof(Resident) << " byte" << endl;
    cout << "Total memory usage: " << (sizeof(Resident) * size) / 1024.0 << " KB" << endl;

    Resident* temp = copyArray(data, size);

    bool continueSort = true;
    while (continueSort) {
        cout << "\n========================================" << endl;
        cout << "Sort Menu:" << endl;
        cout << "1. Sort by age" << endl;
        cout << "2. Sort by daily distance" << endl;
        cout << "3. Sort by carbon emission factor" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int searchNum;
        cin >> searchNum;

        switch (searchNum) {
        case 1:
            SortingSelect(temp, size, 1, "Experiment 1: Sorting by age");
            break;
        case 2:
            SortingSelect(temp, size, 2, "Experiment 2: Sorting by Daily Distance");
            break;
        case 3:
            SortingSelect(temp, size, 3, "Experiment 3: Sorting by Carbon Emission Factor");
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

    // Clean up and sort the array
    delete[] temp;
}

int main() {
    
    bool isintegratData = false;
    int size, num;
    string filename ,title;
    Resident* array = nullptr;

    bool continueData = true;
    while (continueData) {
        cout << "\nPlease enter the CSV file number: \n";
        cout << " 1. City A\n";
        cout << " 2. City B\n";
        cout << " 3. City C\n";
        cout << " 4. All City\n";
        cout << " 5. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> num;

        if (cin.fail()) {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (num == 5) {
            cout << "Exiting program..." << endl;
            break;  
        }

        switch(num) {
        case 1:
            filename = "data/dataset1-cityA.csv";
            title = "City A";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 2:
            filename = "data/dataset2-cityB.csv";
            title = "City B";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 3:
            filename = "data/dataset3-cityC.csv";
            title = "City C";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 4: {
            string files[] = { "data/dataset1-cityA.csv", "data/dataset2-cityB.csv", "data/dataset3-cityC.csv" };
            int totalSize = 0;
            filename = "integare";
            array = integrateCSVFile(files, 3, totalSize);
            size = totalSize;
            title = "All City";
            isintegratData = true;
            break;
        }
        default:
            cout << "\nInvalid choice! Please enter 1, 2, 3, 4, 5." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        
        if (array == nullptr) {
            cout << "Failed to read the file! Please make sure the file exists." << endl;
            cout << "Press any key to exit..." << endl;
            cin.ignore();
            cin.get();
            continue;
        }

        cout << "\nSuccessful read " << size << " Records" << endl;


        bool continueMain = true;
        while (continueMain) {
            cout << "\n========================================" << endl;
            cout << "Main Menu:" << endl;
            cout << "1. Age Group Categorisation" << endl;
            cout << "2. Carbon Emission Analysis" << endl;
            cout << "3. Sort Dataset" << endl;
            cout << "4. Search Dataset" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice: ";

            int mainNum;
            cin >> mainNum;

            switch (mainNum) {
            case 1:
                if (isintegratData) {
                    displayQ4FromArray(array,size,title);
                }
                else { displayQ4(filename, title); }
                break;
            case 2:
                if (isintegratData) {
                    displayQ5FromArray(array, size, title);
                }
                else {
                    displayQ5(filename, title);
                }
                break;
            case 3:
                runSortingExperiments(array, size);
                break;
            case 4:
                runSearchExperiments(array, size);
                break;
            case 5:
                cout << "Exiting search menu..." << endl;
                continueMain = false;
                break;
            default:
                cout << "\nInvalid choice! Please enter 1, 2, or 3." << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }
        }
        
        delete[] array;
    }
    return 0;
}

void printSearchAttributeResult(const string title,const AttributeResult& linearResultUnsort,const AttributeResult& linearResultSort, const AttributeResult& binaryResult) {
    cout << "\n ==================" << title << "================== " << endl;
    cout << endl;

    cout << " Linear Search (Unsorted): " << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << linearResultUnsort.count << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << linearResultUnsort.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << linearResultUnsort.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << linearResultSort.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << " Linear Search (Sorted): " << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << linearResultSort.count << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << linearResultSort.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << linearResultSort.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << linearResultSort.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << " Binary Search (Sorted):" << endl;
    cout << left << setw(25) << "   Records:" << right << setw(10) << binaryResult.count << endl;
    cout << left << setw(25) << "   Number of comparisons:" << right << setw(10) << binaryResult.comparisons << endl;
    cout << left << setw(25) << "   Execution Time:" << right << setw(10) << fixed << setprecision(3) << binaryResult.timeMicroseconds << " microseconds" << endl;
    cout << left << setw(25) << "   Memory usage:" << right << setw(10) << binaryResult.memoryBytes << " bytes" << endl;
    cout << endl;

    cout << "======================================================" << endl;
}
void printSortingAttributeResult(const string title, const AttributeResult& bubbleResult, const AttributeResult& mergeResult, const AttributeResult& quickResult) {
    cout << "\n ==================" << title << "================== " << endl;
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

    cout << "======================================================" << endl;
}
void SortingSelect(Resident *temp,int size,int sortField,string title) {

    AttributeResult bubbleResult = BubbleResult(temp, size, sortField);
    AttributeResult mergeResult = MergeResult(temp, 0, size - 1, sortField);
    AttributeResult quickResult = QuickResult(temp, 0, size - 1, sortField);

    printSortingAttributeResult(title, bubbleResult, mergeResult, quickResult);

    bubbleSort(temp, size, sortField);
    printSortResult(bubbleResult, temp);
}