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

    void DeleteFirst();

    void importCSV(LinkedList *, string);

    void clone(LinkedList &target);
};

//======================================     Import CSV Functions    =====================================================
void importCSV(LinkedList *, string);

//======================================     Analysis Utility Functions    =====================================================
void ageGroupCategorisation(LinkedList *myList, string cityName);

LinkedList *getAgeGroups(LinkedList *, int, int);

string findHighestTransportMode(LinkedList *);

double totalCarbonEmission(LinkedList *);

double averageCarbonEmission(LinkedList *);

void printAgeGroupDetails(LinkedList *, string);

//========================= Carbon Emission Analysis =========================
void printEmissionRow(const string &mode, int count, double totalEmission);

void analyzeEmissions(LinkedList *list, int minAge, int maxAge, const string &groupName);

void performCarbonAnalysis(LinkedList *list, const string &cityLabel);

#endif // End of file
