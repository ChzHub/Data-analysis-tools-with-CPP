#ifndef ASSIGNMENT_HPP
#define ASSIGNMENT_HPP
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

struct Resident
{
public:
    string Id, ModeOfTransport;
    int Age, AverageDayPerMonth;
    double DailyDistance, CarbonEmissionFactor;
    Resident *next;
};

class LinkedList
{
public:
    // Declare head pointer to store the first node of the list
    Resident *head;
    int size;

    LinkedList();
    ~LinkedList();

    // Function to create a new node
    Resident *createNewNode(string, string, int, int, double, double);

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

    Resident *merge(Resident *, Resident *);

    Resident *mergeSort(Resident *);

    void PopulateList(LinkedList *, string);
};

#endif