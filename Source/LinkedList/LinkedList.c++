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

// Function to dynamically assign condition based on user's option
bool LinkedList::getCondition(ResidentNode *a, ResidentNode *b, int option)
{
    // Switch case
    switch (option)
    {
    case 1:
        return a->Age > b->Age; // If case 1, return Age condition
    case 2:
        return a->ModeOfTransport > b->ModeOfTransport; // If case 2, return mode of transport condition
    case 3:
        return a->DailyDistance > b->DailyDistance; // If case 3, return daily distance condition
    case 4:
        return a->CarbonEmissionFactor > b->CarbonEmissionFactor; // If case 4, return carbon emission factor condition
    case 5:
        return a->AverageDayPerMonth > b->AverageDayPerMonth; // If case 5, return average day per month condition
    default:
        return false;
    }
}

// Function to sort the linked list using Bubble Sort algorithm
void LinkedList::BubbleSort(int option, int *numberOfSwaps, size_t *memoryUsage)
{
    int itr = 0, len = getSize();
    bool swapped;

    // Loop every node in the linked list
    while (itr < len - 1)
    {
        // Declare variabels to store the current and previous position of the node
        ResidentNode *curr = head;
        ResidentNode *prev = nullptr;

        swapped = false;

        // Loop until the last element of the list
        while (curr->next != NULL)
        {

            // Declare a variable to store the next position of the node
            ResidentNode *next = curr->next;

            /*If the current value of the node is larger than the next node,
            then swap the values*/

            if (getCondition(curr, next, option))
            {
                swapped = true;
                *numberOfSwaps++;
                /*If the current position is the head, then
                  swap the position of the current node with the next node, and
                  modify the head pointer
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
                    link the previous node to the next node, and move the previous node to next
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

            ResidentNode *temp = head; // Create temp pointer
            // Add all memory usage of the algorithm
            *memoryUsage += sizeof(int) * 2 + sizeof(swapped) + sizeof(ResidentNode) * 4;

            // Loop until the last node
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }

            tail = temp; // Make the current last value into tail
            break;
        }
        // Increment iteration
        itr++;
    }
}

void LinkedList::BubbleSort(ResidentNode *head)
{
    int itr = 0, len = getSize();
    bool swapped;

    // Loop every node in the linked list
    while (itr < len - 1)
    {
        // Declare variabels to store the current and previous position of the node
        ResidentNode *curr = head;
        ResidentNode *prev = nullptr;

        swapped = false;

        // Loop until the last element of the list
        while (curr->next != NULL)
        {

            // Declare a variable to store the next position of the node
            ResidentNode *next = curr->next;

            /*If the current value of the node is larger than the next node,
            then swap the values*/

            if (curr->Age > next->Age)
            {
                swapped = true;
                /*If the current position is the head, then
                  swap the position of the current node with the next node, and
                  modify the head pointer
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
                    link the previous node to the next node, and move the previous node to next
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

ResidentNode *LinkedList::merge(ResidentNode *left, ResidentNode *right)
{
    if (left == NULL)
    {
        return right;
    }
    else if (right == NULL)
    {
        return left;
    }

    if (left->Age < right->Age)
    {
        left->next = merge(left->next, right);
        return left;
    }
    else
    {
        right->next = merge(left, right->next);
        return right;
    }
}

ResidentNode *LinkedList::mergeSort(ResidentNode *head)
{
    if (head == NULL || head->next == NULL)
        return head;

    ResidentNode *slow = head;
    ResidentNode *fast = head;
    ResidentNode *prev = head;

    while (fast != NULL && fast->next != NULL)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }

    // split into two halves
    prev->next = NULL;

    ResidentNode *left = mergeSort(head);
    ResidentNode *right = mergeSort(slow);
    return merge(left, right);
}

void LinkedList::importCSV(LinkedList *list, string filePath)
{
    // Declare a LinkedList an file object
    ifstream file(filePath);
    string line, header;

    if (!file.is_open())
    {
        cout << "Error opening file!" << endl;
        return;
    }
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

LinkedList *LinkedList::clone()
{
    LinkedList *newList = new LinkedList();

    ResidentNode *curr = this->head;

    while (curr)
    {
        newList->InsertAtTail(
            curr->Id,
            curr->ModeOfTransport,
            curr->Age,
            curr->AverageDayPerMonth,
            curr->DailyDistance,
            curr->CarbonEmissionFactor);

        curr = curr->next;
    }

    return newList;
}