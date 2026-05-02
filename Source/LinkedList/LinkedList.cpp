#include "../../Header/LinkedList.hpp"

// Constructor
LinkedList::LinkedList()
{
    head = nullptr;
    tail = nullptr;
    size = 0;
}

// Destructor
LinkedList::~LinkedList()
{
    // Declare temporary pointer for traversal
    ResidentNode *temp = head;

    // While temp is not null
    while (temp != nullptr)
    {

        // Store the next node
        ResidentNode *next = temp->next;

        // Delete temp
        delete temp;

        // Move temp into next node
        temp = next;
    }
}

ResidentNode *LinkedList::createNewNode(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
{
    ResidentNode *newNode = new ResidentNode;
    newNode->Id = Id;
    newNode->ModeOfTransport = ModeOfTransport;
    newNode->Age = Age;
    newNode->AverageDayPerMonth = AverageDayPerMonth;
    newNode->DailyDistance = DailyDistance;
    newNode->CarbonEmissionFactor = CarbonEmissionFactor;
    newNode->next = nullptr;
    ResidentNode *next = nullptr;

    return newNode;
}

// Function to create a new node at the head (first node)
void LinkedList::InsertAtHead(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
{
    // Create new node object
    ResidentNode *resident = createNewNode(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    size++; // Increment the size

    // If there is no node yet, the current node becomes the head and tail
    if (head == NULL)
    {
        head = resident;
        tail = resident;
        return;
    }
    else
    {
        // Else, link the new node to the head, then make the new node into head
        resident->next = head;
        head = resident;
    }
}

// Function to create a new node to insert at tail (last node)
void LinkedList::InsertAtTail(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
{

    // Create a new node object
    ResidentNode *resident = createNewNode(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    size++; // Increment the size

    // If there is no node yet, the current node becomes the head
    if (head == NULL)
    {
        head = resident;
        tail = resident;
        return;
    }
    else
    {
        // Else append the new node after the tail
        tail->next = resident;
        tail = resident; // Make the new node into the new tail
    }
};

void LinkedList::displayList()
{
    ResidentNode *curr = head;

    cout << "\n\n"
         << string(110, '-') << endl;

    cout << left
         << setw(15) << "Resident ID"
         << setw(10) << "Age"
         << setw(25) << "Mode of Transport"
         << setw(20) << "Daily Distance"
         << setw(25) << "Carbon Emission Factor"
         << setw(20) << "Avg Days/Month"
         << endl;

    cout << string(110, '-') << endl;

    while (curr != NULL)
    {
        cout << left
             << setw(15) << curr->Id
             << setw(10) << curr->Age
             << setw(25) << curr->ModeOfTransport
             << setw(20) << curr->DailyDistance
             << setw(25) << curr->CarbonEmissionFactor
             << setw(20) << curr->AverageDayPerMonth
             << endl;

        curr = curr->next;
    }

    cout << string(110, '-') << endl;
}

// Function to get the length of the linked list
int LinkedList::getSize()
{
    return size;
}

void LinkedList::DeleteFirst()
{
    // If head is null, print message and return
    if (head == nullptr)
    {
        cout << "End of file." << endl;
        return;
    }

    // Otherwise, create temp pointer
    ResidentNode *temp = head;

    // Move head to next node
    head = temp->next;

    // Delete temp
    delete temp;

    // Print successful message
    cout << "This node has been deleted successfully!" << endl;
}

void LinkedList::clone(LinkedList &target)
{

    target.head = nullptr;
    target.tail = nullptr;
    target.size = 0;

    ResidentNode *curr = head;

    while (curr)
    {
        target.InsertAtTail(
            curr->Id,
            curr->ModeOfTransport,
            curr->Age,
            curr->AverageDayPerMonth,
            curr->DailyDistance,
            curr->CarbonEmissionFactor);

        curr = curr->next;
    }
}