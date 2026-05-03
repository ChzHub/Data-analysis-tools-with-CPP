#include "../../Header/LinkedList.hpp"

void ageGroupCategorisation(LinkedList *myList, string cityName)
{
    cout << "\n========== " << cityName << " AGE GROUP ANALYSIS ==========\n";

    // Children & Teenager
    LinkedList *teenagerList = getAgeGroups(myList, 6, 17);
    printAgeGroupDetails(teenagerList, "Age Group 6: - 17 ");

    // University Students / Young Adults
    LinkedList *uniStudList = getAgeGroups(myList, 18, 25);
    printAgeGroupDetails(uniStudList, "Age Group: 18-25 ");

    // Working Adults (Early Career)
    LinkedList *earlyWorkingAdult = getAgeGroups(myList, 26, 45);
    printAgeGroupDetails(earlyWorkingAdult, "Age Group: 26-45 ");

    // Working Adults (Late Career)
    LinkedList *lateWorkingAdult = getAgeGroups(myList, 46, 60);
    printAgeGroupDetails(lateWorkingAdult, "Age Group: 46-60 ");

    // Working Adults (Early Career)
    LinkedList *senior = getAgeGroups(myList, 61, 100);
    printAgeGroupDetails(senior, "Age Group: 61 and Above ");

    // Free unused memories after printing
    delete teenagerList;
    delete uniStudList;
    delete earlyWorkingAdult;
    delete lateWorkingAdult;
    delete senior;
}

// Function to print out details of each age group
void printAgeGroupDetails(LinkedList *myList, string title)
{
    if (myList == NULL)
    {
        return;
    }

    string mostUsed = findHighestTransportMode(myList);
    double total = totalCarbonEmission(myList);
    double avg = total / myList->getSize();

    cout << endl
         << string(50, '-') << endl;
    cout << title << endl;
    cout << string(50, '-') << endl;
    cout << "Most preferred mode of transport: " << mostUsed << endl;
    cout << "Total carbon emission: " << total << " kg CO2\n";
    cout << "Average emission per resident: " << avg << " kg CO2\n";
}

// The new list continuously link nodes from currList head until the condition is not satisfied
LinkedList *getAgeGroups(LinkedList *currList, int startingAge, int endingAge)
{
    // Create a new list to store the matching nodes
    LinkedList *newList = new LinkedList();
    ResidentNode *temp = currList->head; // Declare temporary pointer for looping

    // Loop while there is a next node
    while (temp != NULL)
    {

        // If the age matches, copy into the new list
        if (temp->Age >= startingAge && temp->Age <= endingAge)
        {
            newList->InsertAtTail(temp->Id, temp->ModeOfTransport, temp->Age, temp->AverageDayPerMonth, temp->DailyDistance, temp->CarbonEmissionFactor);
        }

        temp = temp->next;
    }

    // If nothing is found, delete list to free memory and return null
    if (newList->getSize() == 0)
    {
        delete newList;
        return NULL;
    }

    return newList; // Else return the new list
}

// Function to get the most preferred transport node
string findHighestTransportMode(LinkedList *list)
{
    // Create temporary pointer for looping
    ResidentNode *temp = list->head;

    // Declare and initialise counts for each mode of transportation
    int carCount = 0, busCount = 0, bicycleCount = 0;
    int walkingCount = 0, schoolBusCount = 0, carPoolCount = 0;

    // Loop until the end of list
    while (temp != NULL)
    {
        // Increment the count for their respective mode
        if (temp->ModeOfTransport == "Car")
            carCount++;
        else if (temp->ModeOfTransport == "Bus")
            busCount++;
        else if (temp->ModeOfTransport == "Bicycle")
            bicycleCount++;
        else if (temp->ModeOfTransport == "Walking")
            walkingCount++;
        else if (temp->ModeOfTransport == "School Bus")
            schoolBusCount++;
        else
            carPoolCount++;

        temp = temp->next;
    }

    // Declare and initialise maxValue as carCount, and mostUsed string to store the mode
    int maxValue = carCount;
    string mostUsed = "Car";

    // Multiple If statements to check for maxValue in all modes
    if (busCount > maxValue) // If bus is bigger, then make bus the most used transport
    {
        maxValue = busCount;
        mostUsed = "Bus";
    }

    // If bicycle is bigger, make bicycle the maxValue
    if (bicycleCount > maxValue)
    {
        maxValue = bicycleCount;
        mostUsed = "Bicycle";
    }

    // Walking
    if (walkingCount > maxValue)
    {
        maxValue = walkingCount;
        mostUsed = "Walking";
    }

    // School bus
    if (schoolBusCount > maxValue)
    {
        maxValue = schoolBusCount;
        mostUsed = "School Bus";
    }

    // Car Pool
    if (carPoolCount > maxValue)
    {
        maxValue = carPoolCount;
        mostUsed = "Car Pool";
    }

    return mostUsed; // Return mode of transport
}

// Function to calculate the total carbon emission in a list
double totalCarbonEmission(LinkedList *list)
{
    ResidentNode *temp = list->head;
    double total = 0;

    // Loop through the list and get the total carbon emission factor for each node
    while (temp != NULL)
    {
        total += temp->CarbonEmissionFactor * temp->DailyDistance * temp->AverageDayPerMonth;
        temp = temp->next;
    }

    return total; // return the total value
}