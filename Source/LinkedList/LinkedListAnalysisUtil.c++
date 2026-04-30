#include "../../Header/assignment.hpp"

// Function to print out details of each age group
void printAgeGroupDetails(LinkedList *list, string title)
{
    if (list == NULL)
    {
        return;
    }

    cout << string(2, '\n') << string(110, '-') << endl;
    cout << title << endl;
    cout << string(110, '-') << endl;
    cout << "Most preferred mode of transport: " << findHighestTransportMode(list) << endl;
    cout << "Total carbon emissions produced: " << totalCarbonEmission(list) << endl;
    cout << "Average carbon emission per resident: " << averageCarbonEmission(list) << endl;
}

// The new list continuously link nodes from currList head until the condition is not satisfied
// Then break the link of the last node to null
LinkedList *AgeGroupCategorisation(LinkedList *currList, int startingAge, int endingAge)
{
    LinkedList *newList = new LinkedList();
    ResidentNode *curr = nullptr;
    ResidentNode *temp = currList->head;

    while (temp != NULL)
    {

        if (temp->Age >= startingAge && temp->Age <= endingAge)
        {
            newList->InsertAtTail(temp->Id, temp->ModeOfTransport, temp->Age, temp->AverageDayPerMonth, temp->DailyDistance, temp->CarbonEmissionFactor);
        }

        temp = temp->next;
    }

    if (newList->getSize() == 0)
    {
        return NULL;
    }

    return newList;
}

// Function to get the most preferred transport node
string findHighestTransportMode(LinkedList *list)
{
    ResidentNode *temp = list->head;

    int carCount = 0, busCount = 0, bicycleCount = 0;
    int walkingCount = 0, schoolBusCount = 0, carPoolCount = 0;

    while (temp != NULL)
    {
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

    int maxValue = carCount;
    string mostUsed = "Car";

    if (busCount > maxValue)
    {
        maxValue = busCount;
        mostUsed = "Bus";
    }
    if (bicycleCount > maxValue)
    {
        maxValue = bicycleCount;
        mostUsed = "Bicycle";
    }
    if (walkingCount > maxValue)
    {
        maxValue = walkingCount;
        mostUsed = "Walking";
    }
    if (schoolBusCount > maxValue)
    {
        maxValue = schoolBusCount;
        mostUsed = "School Bus";
    }
    if (carPoolCount > maxValue)
    {
        maxValue = carPoolCount;
        mostUsed = "Car Pool";
    }

    if (maxValue == 0)
        return "None";

    return mostUsed;
}

// Function to calculate the total carbon emission in a list
double totalCarbonEmission(LinkedList *list)
{
    ResidentNode *temp = list->head;
    double total = 0;

    // Loop through the list and sum the carbon emission for each of the node
    while (temp != NULL)
    {
        total += temp->CarbonEmissionFactor * temp->CarbonEmissionFactor * temp->DailyDistance;
        temp = temp->next;
    }

    return total;
}

// Function to calculate the average carbon emission in a list
double averageCarbonEmission(LinkedList *list)
{
    int length = list->getSize();
    if (length == 0)
    {
        return length;
    }

    return totalCarbonEmission(list) / list->getSize();
}