#include "../../Header/Resident.hpp"

int main()
{

    bool isintegratData = false;
    int size, num;
    string filename, title;
    Resident *array = nullptr;

    bool continueData = true;
    while (continueData)
    {
        cout << "\nPlease enter the CSV file option: \n";
        cout << " 1. City A\n";
        cout << " 2. City B\n";
        cout << " 3. City C\n";
        cout << " 4. All City\n";
        cout << " 5. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> num;

        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (num == 5)
        {
            cout << "Exiting program..." << endl;
            break;
        }

        switch (num)
        {
        case 1:
            filename = "../Data/dataset1-cityA.csv";
            title = "City A";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 2:
            filename = "../Data/dataset2-cityB.csv";
            title = "City B";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 3:
            filename = "../Data/dataset3-cityC.csv";
            title = "City C";
            array = importCSV(filename, size);
            isintegratData = false;
            break;
        case 4:
        {
            string files[] = {"../Data/dataset1-cityA.csv", "../Data/dataset2-cityB.csv", "../Data/dataset3-cityC.csv"};
            int totalSize = 0;
            filename = "integrate";
            array = integrateCSVFile(files, 3, totalSize);
            size = totalSize;
            title = "All City";
            isintegratData = true;
            break;
        }
        default:
            cout << "\nInvalid choice! Please enter 1, 2, 3, 4, 5." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (array == nullptr)
        {
            cout << "Failed to read the file! Please make sure the file exists." << endl;
            cout << "Press any key to exit..." << endl;
            cin.ignore();
            cin.get();
            continue;
        }

        cout << "\nSuccessful read " << size << " Records" << endl;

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

            int mainNum;
            cin >> mainNum;

            switch (mainNum)
            {
            case 1:
                if (isintegratData)
                {
                    displayQ4FromArray(array, size, title);
                }
                else
                {
                    displayQ4(filename, title);
                }
                break;
            case 2:
                if (isintegratData)
                {
                    displayQ5FromArray(array, size, title);
                }
                else
                {
                    displayQ5(filename, title);
                }
                break;
            case 3:
                runSortingExperiments(array, size);
                break;
            case 4:
                runSearchExperiments(array, size);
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

        delete[] array;
    }
    return 0;
}
