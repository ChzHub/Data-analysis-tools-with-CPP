#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <bits/stdc++.h>
#include <iomanip>
#include "Node.c++"

using namespace std;

class LinkedList
{
public:
    // Declare head pointer to store the first node of the list
    Node *head = nullptr;
    string line;

    // Destructor
    ~LinkedList()
    {
        cout << "Delete successful";
    }

    // Testing function to insert node at head (first node)
    void InsertAtHead(string Id)
    {
        Node *node = new Node(Id);
        if (head == NULL)
        {
            head = node;
            return;
        }

        node->next = head;
        head = node;
    }

    // Testing function to insert node at tail (last node)
    void InsertAtTail(string Id)
    {
        Node *curr = head;

        while (curr->next != NULL)
        {
            curr = curr->next;
        }

        Node *node = new Node(Id);
        curr->next = node;
    }

    // Function to create a new node at the head (first node)
    void InsertAtHead(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
    {
        // Create new node object
        Node *node = new Node(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);

        // If there is no node yet, the current node becomes the head
        if (head == NULL)
        {
            head = node;
            return;
        }

        // Else, link the new node to the head
        node->next = head;
        head = node;
    }

    // Function to create a new node to insert at tail (last node)
    void InsertAtTail(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
    {
        // Declare a temporary pointer to the head
        Node *curr = head;

        // Create a new node object
        Node *node = new Node(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);

        // If there is no node yet, the current node becomes the head
        if (head == NULL)
        {
            head = node;
            return;
        }

        // Else, loop the linked list to the last element
        while (curr->next != NULL)
        {
            curr = curr->next;
        }

        // Link the last element to the new node
        curr->next = node;
    };

    // Function to print out all of the node in the linked list
    void toString()
    {
        // Create a temporary address to the head
        Node *curr = head;

        // Loop every single node in the linked list, and print out the values
        while (curr != NULL)
        {
            cout << curr->Id << " With Age: " << curr->Age << endl;
            curr = curr->next;
        }
    }

    // Function to get the length of the linked list
    int getLength()
    {
        int len = 0;
        Node *curr = head;

        while (curr != NULL)
        {
            len++;
            curr = curr->next;
        }
        return len;
    }

    // Function to sort the linked list using Bubble Sort algorithm
    void BubbleSort()
    {
        int itr = 0, len = getLength();
        bool swapped;

        // Loop every node in the linked list
        while (itr < len)
        {
            // Declare variabels to store the current and previous position of the node
            Node *curr = head;
            Node *prev = head;

            swapped = false;

            // Loop until the last element of the list
            while (curr->next != NULL)
            {
                // // Print out the value
                // toString();
                // cout << endl;

                // Declare a variable to store the next position of the node
                Node *next = curr->next;

                /*If the current value of the node is larger than the next node,
                then swap the values*/

                if (curr->Age > next->Age)
                {
                    swapped = true;

                    /*If the current position is the head, then
                      swap the position of the current node with the next node, and
                      modify the current head pointer
                    */
                    if (curr == head)
                    {
                        curr->next = next->next;
                        next->next = curr;
                        prev = next;
                        head = prev;
                    }
                    else
                    {
                        /*
                        Else, keep track of the previous position,
                        then swap the position of the next node with the current node,
                        after that move the previous position to next
                         */
                        curr->next = next->next;
                        next->next = curr;
                        prev->next = next;
                        prev = next;
                    }

                    // Continue the loop to compare with other nodes
                    continue;
                }

                // If the next node has a larger value, move the previous position to current position, and current position to the next node
                prev = curr;
                curr = curr->next;
            }

            // Break the loop if all nodes are sorted
            if (!swapped)
            {
                break;
            }

            // Increment iteration
            itr++;
        }
    }

    void DeleteFirst()
    {
        Node *temp = head;
        head = temp->next;
        delete temp;

        cout << "This node has been deleted successfully!";
    }
};
void PopulateList(LinkedList *list, string filePath);
LinkedList *AgeGroupCategorisation(LinkedList *currList, int startingAge, int endingAge);
string findHighestTransportMode(LinkedList *list);
double totalCarbonEmission(LinkedList *list);
double averageCarbonEmission(LinkedList *list);

int main()
{
    /*=====================================================================================================================
       1. Program Implementation
     =====================================================================================================================
   */
    LinkedList *myList = new LinkedList;
    PopulateList(myList, "dataset1-cityA.csv");
    PopulateList(myList, "dataset2-cityB.csv");
    PopulateList(myList, "dataset3-cityC.csv");

    // Sort the list
    myList->BubbleSort();

    /*=====================================================================================================================
        2. Age Group Categorization
      =====================================================================================================================
    */
    LinkedList *teenagerList = AgeGroupCategorisation(myList, 6, 17);

    cout << "Age Group 6 - 17 (Children & Teenagers): " << endl;
    cout << string(110, '-') << endl;
    cout << "Most preferred mode of transport: " << findHighestTransportMode(teenagerList) << endl;
    cout << "Total carbon emissions produced: " << totalCarbonEmission(teenagerList) << endl;
    cout << "Average carbon emission per resident: " << averageCarbonEmission(teenagerList) << endl;
}

// Function to populate list with the dataset
void PopulateList(LinkedList *list, string filePath)
{
    // Declare a LinkedList an file object
    ifstream file(filePath);
    string line, header;

    // Remove the header
    getline(file, header);

    // Loop through the file line by line
    while (getline(file, line))
    {
        /*Create a string stream object to read the line as a stream,
        and break the string into single words with delimiter
        */
        istringstream iss(line);
        char del = ',';
        string Id, ModeOfTransport, placeholder;
        int Age, AverageDayPerMonth;
        double DailyDistance, CarbonEmissionFactor;

        // Get each string from the line and declare variables
        getline(iss, Id, del);

        getline(iss, placeholder, del);
        Age = stoi(placeholder);

        getline(iss, ModeOfTransport, del);

        getline(iss, placeholder, del);
        DailyDistance = stod(placeholder);

        getline(iss, placeholder, del);
        CarbonEmissionFactor = stod(placeholder);

        getline(iss, placeholder, del);
        AverageDayPerMonth = stoi(placeholder);

        // Insert the node at the end of the list
        list->InsertAtTail(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    };
}

/*  6–17: Children & Teenagers
    18–25: University Students / Young Adults
    26–45: Working Adults (Early Career)
    46–60: Working Adults (Late Career)
    61–100: Senior Citizens / Retirees
 */

// This is assuming that the list is sorted and only work sequentially
// The new list continuously link nodes from currList head until the condition is not satisfied
// Then break the link of the last node to null
LinkedList *AgeGroupCategorisation(LinkedList *currList, int startingAge, int endingAge)
{
    LinkedList *newList = new LinkedList();
    Node *ptr = nullptr;
    Node *temp = currList->head;

    while (temp->next != NULL && temp != NULL && temp->Age >= startingAge && temp->Age <= endingAge)
    {

        ptr = temp;
        if (newList->head == NULL)
        {
            newList->head = ptr;
        }

        temp = temp->next;
    }
    currList->head = temp;
    ptr->next = nullptr;

    return newList;
}

// Function to get the most preferred transport node
string findHighestTransportMode(LinkedList *list)
{

    // Declare temporary pointer to the head of the list, and individual transport mode counters
    Node *temp = list->head;
    int carCount, busCount, bicycleCount, walkingCount, schoolBusCount, carPoolCount;
    carCount = busCount = bicycleCount = walkingCount = schoolBusCount = carPoolCount = 0;

    // Loop through the entire list
    while (temp != NULL)
    {
        // Identify the mode of transport for each node, then increment the corresponding counter by 1
        if (temp->ModeOfTransport == "Car")
        {
            carCount++;
        }
        else if (temp->ModeOfTransport == "Bus")
        {
            busCount++;
        }
        else if (temp->ModeOfTransport == "Bicycle")
        {
            bicycleCount++;
        }
        else if (temp->ModeOfTransport == "Walking")
        {
            walkingCount++;
        }
        else if (temp->ModeOfTransport == "School Bus")
        {
            schoolBusCount++;
        }
        else
        {
            carPoolCount++;
        }
        temp = temp->next;
    }

    // Obtain the max value by comparing all of the counter
    int maxValue = max({carCount, busCount, bicycleCount, walkingCount, schoolBusCount, carPoolCount});

    // Identify which of the count has the max value then return the transportation mode
    if (carCount == maxValue)
    {
        return "Car";
    }
    else if (busCount == maxValue)
    {
        return "Bus";
    }
    else if (bicycleCount == maxValue)
    {
        return "Bicycle";
    }
    else if (walkingCount == maxValue)
    {
        return "Walking";
    }
    else if (schoolBusCount == maxValue)
    {
        return "School Bus";
    }
    else
    {
        return "Car Pool";
    }
}

// Function to calculate the total carbon emission in a list
double totalCarbonEmission(LinkedList *list)
{
    Node *temp = list->head;
    double total = 0;

    // Loop through the list and sum the carbon emission for each of the node
    while (temp != NULL)
    {
        total += temp->CarbonEmissionFactor;
        temp = temp->next;
    }

    return total;
}

// Function to calculate the average carbon emission in a list
double averageCarbonEmission(LinkedList *list)
{
    return totalCarbonEmission(list) / list->getLength();
}