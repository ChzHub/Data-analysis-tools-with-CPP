#include "LinkedList.c++"

void PopulateList(LinkedList *list, string filePath);
LinkedList *AgeGroupCategorisation(LinkedList *currList, int startingAge, int endingAge);
string findHighestTransportMode(LinkedList *list);
double totalCarbonEmission(LinkedList *list);
double averageCarbonEmission(LinkedList *list);
void printAgeGroupDetails(LinkedList *list, string title);

int main()
{
    // LinkedList *testing = new LinkedList;
    // testing->InsertAtHead("A001", 1);
    // testing->InsertAtHead("A002", 2);
    // testing->InsertAtHead("A003", 3);
    // testing->InsertAtHead("A004", 4);
    // testing->InsertAtHead("A005", 5);

    // testing->head = testing->mergeSort(testing->head);
    // testing->toString();

    /*=====================================================================================================================
        1. Program Implementation
      =====================================================================================================================
    */

    LinkedList *myList = new LinkedList();
    PopulateList(myList, "Data/dataset1-cityA.csv");
    PopulateList(myList, "Data/dataset2-cityB.csv");
    PopulateList(myList, "Data/dataset3-cityc.csv");

    // Sort the list
    myList->BubbleSort();

    /*=====================================================================================================================
        2. Age Group Categorization
      =====================================================================================================================
    */

    // Children & Teenager
    LinkedList *teenagerList = AgeGroupCategorisation(myList, 6, 17);
    printAgeGroupDetails(teenagerList, "Age Group 6 - 17 (Children & Teenagers): ");

    // University Students / Young Adults
    LinkedList *uniStudList = AgeGroupCategorisation(myList, 18, 25);
    printAgeGroupDetails(uniStudList, "Age Group 18-25 (University Students / Young Adults): ");

    // Working Adults (Early Career)
    LinkedList *earlyWorkingAdult = AgeGroupCategorisation(myList, 26, 45);
    printAgeGroupDetails(earlyWorkingAdult, "Age Group 26-45 (Working Adults (Early Career)): ");

    // Working Adults (Late Career)
    LinkedList *lateWorkingAdult = AgeGroupCategorisation(myList, 46, 60);
    printAgeGroupDetails(lateWorkingAdult, "Age Group 46-60 (Working Adult (Late Career)): ");

    // Working Adults (Early Career)
    LinkedList *senior = AgeGroupCategorisation(myList, 61, 100);
    printAgeGroupDetails(senior, "Age Group 61-100 (Senior): ");
}

void printAgeGroupDetails(LinkedList *list, string title)
{
    cout << string(2, '\n') << string(110, '-') << endl;
    cout << title << endl;
    cout << string(110, '-') << endl;
    cout << "Most preferred mode of transport: " << findHighestTransportMode(list) << endl;
    cout << "Total carbon emissions produced: " << totalCarbonEmission(list) << endl;
    cout << "Average carbon emission per resident: " << averageCarbonEmission(list) << endl;
}

// Function to populate list with the dataset
void PopulateList(LinkedList *list, string filePath)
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

/*  6–17: Children & Teenagers
    18–25: University Students / Young Adults
    26–45: Working Adults (Early Career)
    46–60: Working Adults (Late Career)
    61–100: Senior Citizens / Retirees
 */

// The new list continuously link nodes from currList head until the condition is not satisfied
// Then break the link of the last node to null
LinkedList *AgeGroupCategorisation(LinkedList *currList, int startingAge, int endingAge)
{
    LinkedList *newList = new LinkedList();
    Resident *curr = nullptr;
    Resident *temp = currList->head;

    while (temp != NULL)
    {

        if (temp->Age >= startingAge && temp->Age <= endingAge)
        {
            newList->InsertAtTail(temp->Id, temp->ModeOfTransport, temp->Age, temp->AverageDayPerMonth, temp->DailyDistance, temp->CarbonEmissionFactor);
        }

        temp = temp->next;
    }

    return newList;
}

// Function to get the most preferred transport node
string findHighestTransportMode(LinkedList *list)
{

    // Declare temporary pointer to the head of the list, and individual transport mode counters
    Resident *temp = list->head;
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

    if (maxValue == 0)
    {
        return "None";
    }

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
    Resident *temp = list->head;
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
    int length = list->getSize();
    if (length == 0)
    {
        return length;
    }

    return totalCarbonEmission(list) / list->getSize();
}