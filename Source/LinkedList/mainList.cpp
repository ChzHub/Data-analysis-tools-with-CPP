#include "../../Header/LinkedList.hpp"
#include "../../Header/LinkedListSort.hpp"
#include "../../Header/LinkedListSearch.hpp"
#include "../../Header/LinkedListSortDisplay.hpp"
#include "../../Header/LinkedListSearchDisplay.hpp"

void checkInput(int *option);

int main()
{
    bool isintegratData = false;
    int option;

    bool continueData = true;
    while (continueData)
    {
        string filePath, title;
        LinkedList *myList = new LinkedList();

        cout << "\nPlease enter the CSV file option: \n";
        cout << " 1. City A\n";
        cout << " 2. City B\n";
        cout << " 3. City C\n";
        cout << " 4. All City\n";
        cout << " 5. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> option;

        checkInput(&option);

        if (option == 5)
        {
            cout << "Exiting program..." << endl;
            break;
        }

        switch (option)
        {
        case 1:
            filePath = "../Data/dataset1-cityA.csv";
            title = "City A";
            importCSV(myList, filePath);
            isintegratData = false;
            break;
        case 2:
            filePath = "../Data/dataset2-cityB.csv";
            title = "City B";
            importCSV(myList, filePath);
            isintegratData = false;
            break;
        case 3:
            filePath = "../Data/dataset3-cityC.csv";
            title = "City C";
            importCSV(myList, filePath);
            isintegratData = false;
            break;

        case 4:

            importCSV(myList, "../Data/dataset1-cityA.csv");
            importCSV(myList, "../Data/dataset2-cityB.csv");
            importCSV(myList, "../Data/dataset3-cityC.csv");
            title = "All City";
            isintegratData = true;
            break;

        default:
            cout << "\nInvalid choice! Please enter 1, 2, 3, 4, 5." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (myList->head == nullptr)
        {
            cout << "Failed to read the file! Please make sure the file exists." << endl;
            cout << "Press any key to exit..." << endl;
            cin.ignore();
            cin.get();
            continue;
        }

        cout << "\nSuccessful read " << myList->size << " Records" << endl;

        bool continueMain = true;
        while (continueMain)
        {
            cout << "\n=========================================================" << endl;
            cout << "Main Menu:" << endl;
            cout << "1. Age Group Categorisation" << endl;
            cout << "2. Carbon Emission Analysis" << endl;
            cout << "3. Sort Experiment" << endl;
            cout << "4. Search Experiment" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice: ";

            int mainOption;
            cin >> mainOption;

            switch (mainOption)
            {
            case 1:
                ageGroupCategorisation(myList, title);
                break;
            case 2:
                performCarbonAnalysis(myList, title);
                break;
            case 3:
                int choice;

                do
                {
                    choice = getSortChoice();
                    checkInput(&choice);

                    switch (choice)
                    {
                    case 1:
                        runSortResults(*myList, "AGE");
                        break;

                    case 2:
                        runSortResults(*myList, "DISTANCE");
                        break;

                    case 3:
                        runSortResults(*myList, "CARBON");
                        break;

                    case 4:
                        cout << "Exiting sort menu...\n";
                        break;

                    default:
                        cout << "Invalid choice!\n";
                    }

                } while (choice != 4);

                break;
            case 4:

                do
                {
                    choice = getSearchChoice();
                    checkInput(&choice);

                    switch (choice)
                    {
                    case 1:
                        runSearchResult(*myList, choice);
                        break;

                    case 2:
                        runSearchResult(*myList, choice);
                        break;

                    case 3:
                        runSearchResult(*myList, choice);
                        break;

                    case 4:
                        cout << "Exiting search menu...\n";
                        break;

                    default:
                        cout << "Invalid choice!\n";
                    }

                } while (choice != 4);

                break;
            case 5:
                cout << "Exiting search menu..." << endl;
                continueMain = false;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }
        }

        delete myList;
    }
    return 0;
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