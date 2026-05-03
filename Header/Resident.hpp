#ifndef RESIDENT_H
#define RESIDENT_H

#include <string>

#include <fstream>
#include <sstream>

#include <iostream>
#include <iomanip>
#include <chrono>
#include <map>
using namespace std;
using namespace chrono;

struct Resident
{
    string Id, ModeOfTransport;
    int Age, AverageDayPerMonth;
    double DailyDistance, CarbonEmissionFactor;
};

struct AttributeResult
{
    int *indices;
    int count;
    long long comparisons;
    long timeMicroseconds;
    long long memoryBytes;

    AttributeResult() // Constructor
        : indices(nullptr), count(0), comparisons(0), timeMicroseconds(0), memoryBytes(0)
    {
    }

    ~AttributeResult()
    { // Destructor
        if (indices != nullptr)
        {
            delete[] indices;
            indices = nullptr;
        }
    }

    // Copying is prohibited.
    AttributeResult(const AttributeResult &) = delete;
    AttributeResult &operator=(const AttributeResult &) = delete;

    // Move constructor
    AttributeResult(AttributeResult &&other) noexcept //&& represents a right-value reference
        : indices(other.indices), count(other.count), comparisons(other.comparisons), timeMicroseconds(other.timeMicroseconds), memoryBytes(other.memoryBytes)
    { // 1. Stealing resources from others

        other.indices = nullptr; // 2. Make other point to nothing/empty
        other.count = 0;         // 3. Reset the state of other
    }

    // Move assignment operator
    // noexcept: Do not throw exceptions
    // other: Temporary object
    AttributeResult &operator=(AttributeResult &&other) noexcept
    {
        if (this != &other)
        { // Check self-assignment

            delete[] indices; // Release the resources of the current object

            // Stealing resources from others
            indices = other.indices;
            count = other.count;
            comparisons = other.comparisons;
            timeMicroseconds = other.timeMicroseconds;
            memoryBytes = other.memoryBytes;

            other.indices = nullptr;
            other.count = 0;
        }
        return *this;
    }
};

// ===================================================== Dynamic Array =====================================================
class DynamicArray
{
private:
    Resident *data;
    int size;
    int capacity;

    void resize();

public:
    DynamicArray();
    ~DynamicArray();

    void push_back(Resident r);
    Resident get(int index);
    int getSize();
};

// ===================================================== Function Declarations =====================================================

int getAgeGroup(int age);
DynamicArray readCSV(string filename);

//===================================================== Analysis Utility Functions =====================================================
void analyze(DynamicArray &residents, string cityName);
void displayQ4FromArray(Resident *array, int size, string title);
void displayQ4(string data, string title);

//===================================================== Carbon Emission Analysis =====================================================
void carbonAnalysis(DynamicArray &residents, string cityName);
void displayQ5FromArray(Resident *array, int size, string title);
void displayQ5(string filename, string title);

//===================================================== Import CSV Functions =====================================================

Resident *importCSV(string filename, int &size);
Resident *integrateCSVFile(const string files[], int fileCount, int &totalSize);

Resident *copyArray(Resident source[], int size);

//===================================================== Sorting Algorithms =====================================================
int compare(Resident a, Resident b, int sortField);

void bubbleSort(Resident *array, int size, int sortField);
void mergeCompare(Resident *array, int left, int mid, int right, int sortField);
void mergeSort(Resident *array, int left, int right, int sortField);
int partition(Resident *array, int low, int high, int sortField, int depth, int &maxDepth);
void quickSort(Resident *array, int low, int high, int sortField, int depth, int &maxDepth);

//===================================================== Display Sort Functions =====================================================
AttributeResult BubbleResult(Resident array[], int size, int sortField);
AttributeResult MergeResult(Resident array[], int left, int right, int sortField);
AttributeResult QuickResult(Resident array[], int left, int right, int sortField);

void runSortingExperiments(Resident data[], int size);
void printSortResult(const AttributeResult &result, Resident array[]);
void SortingSelect(Resident *bubbleTemp, Resident *mergeTemp, Resident *quickTemp, int size, int sortField, string title);

//===================================================== Searching Algorithms =====================================================
AttributeResult linearSearchByAge(Resident *array, int size, int minAge, int maxAge);
AttributeResult linearSearchByMode(Resident *array, int size, string mode);
AttributeResult linearSearchByDistance(Resident *array, int size, double threshold, bool greaterThan);

AttributeResult binarySearchByAge(Resident *array, int size, int minAge, int maxAge);
AttributeResult binarySearchByMode(Resident *array, int size, const string &mode);
AttributeResult binarySearchByDistance(Resident *array, int size, double threshold, bool greaterThan);

int findFirstIndexByDistance(Resident array[], int size, double distance, long long &comparisons);

//===================================================== Display Search Functions =====================================================
void runSearchExperiments(Resident data[], int size);
void printSearchResult(const AttributeResult &result, Resident arr[], const string &title);
void printSearchAttributeResult(const string title, const AttributeResult &linearResultUnsort, const AttributeResult &binaryResult);

void SearchAgeRang(Resident *array, Resident *temp, int size);
void SearchMode(Resident *array, Resident *temp, int size);
void SearchDistance(Resident *array, Resident *temp, int size);

#endif
