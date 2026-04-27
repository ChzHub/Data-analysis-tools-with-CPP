#ifndef ASSIGNMENT_HPP
#define ASSIGNMENT_HPP
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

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
    int size;

    LinkedList();
    ~LinkedList();

    // Function to create a new node
    ResidentNode *createNewNode(string, string, int, int, double, double);

    // Function to create a new node and insert at the head (first node)
    void InsertAtHead(string, string, int, int, double, double);

    // TODO: REMOVE THIS (TESTING FUNCTION)
    void InsertAtHead(string, int);

    // Function to create a new node to insert at tail (last node)
    void InsertAtTail(string, string, int, int, double, double);

    // Function to print out all of the node in the linked list
    void displayList();

    // Find the size
    int getSize();

    // Function to sort the linked list using Bubble Sort algorithm
    void BubbleSort();

    void DeleteFirst();

    ResidentNode *merge(ResidentNode *, ResidentNode *);

    ResidentNode *mergeSort(ResidentNode *);

    void PopulateList(LinkedList *, string);
};

//======================================     Analysis Utility Functions for Linked List    =====================================================
void PopulateList(LinkedList *, string);

LinkedList *AgeGroupCategorisation(LinkedList *, int, int);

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