#include "../../Header/LinkedList.hpp"

void ageGroupCategorisation(LinkedList *myList, string cityName)
{
    cout << "\n========== " << cityName << " AGE GROUP ANALYSIS ==========\n";

    // Children & Teenager
    LinkedList *teenagerList = getAgeGroups(myList, 6, 17);
    printAgeGroupDetails(teenagerList, "Age Group 6 - 17 ");

    // University Students / Young Adults
    LinkedList *uniStudList = getAgeGroups(myList, 18, 25);
    printAgeGroupDetails(uniStudList, "Age Group 18-25 ");

    // Working Adults (Early Career)
    LinkedList *earlyWorkingAdult = getAgeGroups(myList, 26, 45);
    printAgeGroupDetails(earlyWorkingAdult, "Age Group 26-45 ");

    // Working Adults (Late Career)
    LinkedList *lateWorkingAdult = getAgeGroups(myList, 46, 60);
    printAgeGroupDetails(lateWorkingAdult, "Age Group 46-60 ");

    // Working Adults (Early Career)
    LinkedList *senior = getAgeGroups(myList, 61, 100);
    printAgeGroupDetails(senior, "Age Group ");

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
// Then break the link of the last node to null
LinkedList *getAgeGroups(LinkedList *currList, int startingAge, int endingAge)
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
        delete newList;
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
        total += temp->CarbonEmissionFactor * temp->DailyDistance * temp->AverageDayPerMonth;
        temp = temp->next;
    }

    return total;
}