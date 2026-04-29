#include "LinkedListAnalysisUtil.c++"

void checkInput(int *option);
void displayDatasetSelection();
void datasetOperation(LinkedList *myList, int option);
void displayOperationMenu(LinkedList *myList);
void operationMenuSelection(LinkedList *myList, int option);
void displayPerformanceMetrics(long duration, int numberOfSwaps, int dataSize, size_t memoryUsage);

int main()
{
  LinkedList *myList = new LinkedList();
  int option;

  /*=====================================================================================================================
      1. Program Implementation
    =====================================================================================================================
  */
  while (true)
  {
    displayDatasetSelection();
    cin >> option;
    checkInput(&option);

    datasetOperation(myList, option);
    myList->displayList();
    cout << myList->size;
    displayOperationMenu(myList);
  }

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

void displayPerformanceMetrics(long duration, int numberOfSwaps, int dataSize, size_t memoryUsage)
{
  cout << "Execution Time: " << duration << " microseconds" << endl;
  cout << "Number of Swaps: " << numberOfSwaps << endl;
  cout << "Data Size: " << dataSize << " elements" << endl;
  cout << "Memory Usage (Array): " << memoryUsage << " bytes" << endl;
  cout << endl;
}

void checkInput(int *option)
{
  while (cin.fail())
  {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input!" << endl;
    cout << "Your Option: ";
    cin >> *option;
  }
}

void displayDatasetSelection()
{
  cout << endl
       << "Please select the dataset involved: " << endl;
  cout << "1. Dataset A" << endl
       << "2. Dataset B" << endl
       << "3. Dataset C" << endl
       << "4. All Datasets" << endl
       << "5. Exit Program" << endl;
  cout << "Your Option: ";
}

void datasetOperation(LinkedList *myList, int option)
{
  switch (option)
  {

  case 1:
    PopulateList(myList, "Data/dataset1-cityA.csv");
    break;

  case 2:
    PopulateList(myList, "Data/dataset2-cityB.csv");
    break;

  case 3:
    PopulateList(myList, "Data/dataset3-cityc.csv");
    break;

  case 4:
    PopulateList(myList, "Data/dataset1-cityA.csv");
    PopulateList(myList, "Data/dataset2-cityB.csv");
    PopulateList(myList, "Data/dataset3-cityc.csv");
    break;

  case 5:
    cout << "Exiting the program....";
    exit(0);
    break;

  default:
    cout << "Invalid input" << endl;
  }
}

void displayOperationMenu(LinkedList *myList)
{
  int option = 0;
  while (true)
  {
    cout << endl
         << "Please select your operations: " << endl;
    cout << "1. Display Dataset" << endl
         << "2. Age Group Categorisation" << endl
         << "3. Carbon Emission Analysis" << endl
         << "4. Sort Dataset" << endl
         << "5. Filter Dataset" << endl
         << "6. Back" << endl;

    cout << "Your Option: ";
    cin >> option;

    checkInput(&option);

    if (option == 6)
    {
      break; // exit loop
    }

    operationMenuSelection(myList, option);
  }
}

void sortExperiment(LinkedList *myList, int option)
{
  size_t memoryUsage = myList->getSize() * sizeof(ResidentNode);
  int numberOfSwaps = 0;

  auto start = steady_clock::now();
  myList->BubbleSort(option, &numberOfSwaps, &memoryUsage);
  auto end = steady_clock::now();

  long duration = duration_cast<nanoseconds>(end - start).count();
  myList->displayList();

  displayPerformanceMetrics(duration, numberOfSwaps, myList->getSize(), memoryUsage);
}

void operationMenuSelection(LinkedList *myList, int option)
{
  switch (option)
  {
  case 1:
    // Display List
    myList->displayList();
    break;

  case 2: // Age Group Categorisation
    break;

  case 3: // Carbon Analysis here
    break;
  case 4:
    cout << "Please select which data to be sorted: " << endl;
    cout << "1. Age" << endl
         << "2. Mode of Transport" << endl
         << "3. Daily Distance" << endl
         << "4. Carbon Emission Factor (kg CO₂/km)" << endl
         << "5. Average Day per Month" << endl;
    cout << "Your Option: ";

    cin >> option;
    checkInput(&option);
    sortExperiment(myList, option);
    break;

  case 5:
    cout << "Please select which data to be filtered: " << endl;
    cout << "1. Age" << endl
         << "2. Mode of Transport" << endl
         << "3. Daily Distance" << endl
         << "4. Carbon Emission Factor (kg CO₂/km)" << endl
         << "5. Average Day per Month" << endl;
    cout << "Your Option: ";

    break;
  }
  string placeholder;
  cout << "Press any key to continue...";
  cin >> placeholder;
}
