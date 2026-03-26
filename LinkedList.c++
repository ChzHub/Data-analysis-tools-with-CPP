#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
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
        Node *curr = head;
        while (curr != NULL)
        {
            Node *temp = curr;
            curr = curr->next;
            delete temp;
        }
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
            cout << curr->Id << " With Age: " << curr->Age << "    ";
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
                // Print out the value
                toString();
                cout << endl;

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
};
LinkedList PopulateList(string filePath);

int main()
{
    LinkedList myList = PopulateList("dataset1-cityA.csv");

    myList.BubbleSort();

    // list.InsertAtHead("A001");
    // list.InsertAtHead("A002");
    // list.InsertAtTail("A003");
}

// Function to populate list with the dataset
LinkedList PopulateList(string filePath)
{
    // Declare a LinkedList an file object
    LinkedList list;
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
        list.InsertAtTail(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    };

    // Return completed list
    return list;
}