#include "..\\Header\\assignment.hpp"

// Constructor
LinkedList::LinkedList()
{
    head = nullptr;
    size = 0;
}

// Destructor
LinkedList::~LinkedList()
{
    cout << "Delete successful";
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
    ResidentNode *node = createNewNode(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    size++; // Increment the size

    // If there is no node yet, the current node becomes the head
    if (head == NULL)
    {
        head = node;
    }
    else
    {
        // Else, link the new node to the head
        node->next = head;
        head = node;
    }
}

void LinkedList::InsertAtHead(string Id, int Age)
{
    // Create new node object
    ResidentNode *node = new ResidentNode();
    node->Id = Id;
    node->Age = Age;
    size++; // Increment the size

    // If there is no node yet, the current node becomes the head
    if (head == NULL)
    {
        head = node;
    }
    else
    {
        // Else, link the new node to the head
        node->next = head;
        head = node;
    }
}

// Function to create a new node to insert at tail (last node)
void LinkedList::InsertAtTail(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
{
    // Declare a temporary pointer to the head
    ResidentNode *curr = head;

    // Create a new node object
    ResidentNode *node = createNewNode(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    size++; // Increment the size

    // If there is no node yet, the current node becomes the head
    if (head == NULL)
    {
        head = node;
        return;
    }
    else
    {
        // Else, loop the linked list to the last element
        while (curr->next != NULL)
        {
            curr = curr->next;
        }

        // Link the last element to the new node
        curr->next = node;
    }
};

// Function to print out all of the node in the linked list
void LinkedList::displayList()
{
    // Create a temporary address to the head
    ResidentNode *curr = head;

    // Loop every single node in the linked list, and print out the values
    while (curr != NULL)
    {
        cout << curr->Id << " With Age: " << curr->Age << endl;
        curr = curr->next;
    }
}

// Function to get the length of the linked list
int LinkedList::getSize()
{
    return size;
}

// Function to sort the linked list using Bubble Sort algorithm
void LinkedList::BubbleSort()
{
    int itr = 0, len = getSize();
    bool swapped;

    // Loop every node in the linked list
    while (itr < len)
    {
        // Declare variabels to store the current and previous position of the node
        ResidentNode *curr = head;
        ResidentNode *prev = head;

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
    ResidentNode *temp = head;
    head = temp->next;
    delete temp;

    cout << "This node has been deleted successfully!";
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

void LinkedList::PopulateList(LinkedList *list, string filePath)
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