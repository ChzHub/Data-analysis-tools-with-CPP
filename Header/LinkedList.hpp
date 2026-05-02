#ifndef ASSIGNMENT_HPP
#define ASSIGNMENT_HPP
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <limits>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace std::chrono;

//======================================     Linked List Node and Class     =====================================================
struct ResidentNode
{
public:
    string Id, ModeOfTransport;
    int Age, AverageDayPerMonth;
    double DailyDistance, CarbonEmissionFactor;
    ResidentNode *next;
};

class LinkedList
{
public:
    // Declare head pointer to store the first node of the list
    ResidentNode *head;
    ResidentNode *tail;
    int size;

    LinkedList();
    ~LinkedList();

    // Function to create a new node
    ResidentNode *createNewNode(string, string, int, int, double, double);

    // Function to create a new node and insert at the head (first node)
    void InsertAtHead(string, string, int, int, double, double);

    // Function to create a new node to insert at tail (last node)
    void InsertAtTail(string, string, int, int, double, double);

    // Function to print out all of the node in the linked list
    void displayList();

    // Find the size
    int getSize();

    bool getCondition(ResidentNode *, ResidentNode *, int);

    // Function to sort the linked list using Bubble Sort algorithm
    void BubbleSort(int, int *, size_t *);

    void BubbleSort(ResidentNode *);

    void DeleteFirst();

    ResidentNode *merge(ResidentNode *, ResidentNode *);

    ResidentNode *mergeSort(ResidentNode *);

    void importCSV(LinkedList *, string);

    LinkedList *clone();
};

//======================================     Analysis Utility Functions for Linked List    =====================================================
void importCSV(LinkedList *, string);

void ageGroupCategorisation(LinkedList *myList, string cityName);

LinkedList *getAgeGroups(LinkedList *, int, int);

string findHighestTransportMode(LinkedList *);

double totalCarbonEmission(LinkedList *);

double averageCarbonEmission(LinkedList *);

void printAgeGroupDetails(LinkedList *, string);

//======================================     Sorting Algorithm for Linked List    =====================================================

void bubbleSort(ResidentNode *);

ResidentNode *mergeSort(ResidentNode *);

ResidentNode *merge(ResidentNode *, ResidentNode *);

//======================================     Searching Algorithm for Linked List    =====================================================

ResidentNode *linear(ResidentNode *, int);

ResidentNode *interpolation(ResidentNode *, int);

#endif // End of file