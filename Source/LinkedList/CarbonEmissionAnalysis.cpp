#include "../../Header/LinkedList.hpp"

void printEmissionRow(const string& mode, int count, double totalEmission)
{
    double avg = (count == 0) ? 0 : (totalEmission / count);

    cout << left << setw(20) << mode
        << setw(10) << count
        << setw(20) << fixed << setprecision(2) << totalEmission
        << fixed << setprecision(3) << avg << "\n";
}

void analyzeEmissions(LinkedList* list, int minAge, int maxAge, const string& groupName)
{
    int bicycleCount = 0, walkingCount = 0, schoolBusCount = 0;
    int carpoolCount = 0, carCount = 0, busCount = 0;

    double bicycleEmission = 0, walkingEmission = 0, schoolBusEmission = 0;
    double carpoolEmission = 0, carEmission = 0, busEmission = 0;

    int totalResidents = 0;
    double totalEmissionAgeGroup = 0;

    string mostUsedMode = "None";
    int maxCount = 0;

    ResidentNode* temp = list->head;

    while (temp != nullptr)
    {
        if (temp->Age >= minAge && temp->Age <= maxAge)
        {
            totalResidents++;

            double emission =
                temp->DailyDistance *
                temp->CarbonEmissionFactor *
                temp->AverageDayPerMonth;

            totalEmissionAgeGroup += emission;

            if (temp->ModeOfTransport == "Bicycle")
            {
                bicycleCount++;
                bicycleEmission += emission;
            }
            else if (temp->ModeOfTransport == "Walking")
            {
                walkingCount++;
                walkingEmission += emission;
            }
            else if (temp->ModeOfTransport == "School Bus")
            {
                schoolBusCount++;
                schoolBusEmission += emission;
            }
            else if (temp->ModeOfTransport == "Carpool")
            {
                carpoolCount++;
                carpoolEmission += emission;
            }
            else if (temp->ModeOfTransport == "Car")
            {
                carCount++;
                carEmission += emission;
            }
            else if (temp->ModeOfTransport == "Bus")
            {
                busCount++;
                busEmission += emission;
            }
        }

        temp = temp->next;
    }

    if (bicycleCount > maxCount)
    {
        maxCount = bicycleCount;
        mostUsedMode = "Bicycle";
    }
    if (walkingCount > maxCount)
    {
        maxCount = walkingCount;
        mostUsedMode = "Walking";
    }
    if (schoolBusCount > maxCount)
    {
        maxCount = schoolBusCount;
        mostUsedMode = "School Bus";
    }
    if (carpoolCount > maxCount)
    {
        maxCount = carpoolCount;
        mostUsedMode = "Carpool";
    }
    if (carCount > maxCount)
    {
        maxCount = carCount;
        mostUsedMode = "Car";
    }
    if (busCount > maxCount)
    {
        maxCount = busCount;
        mostUsedMode = "Bus";
    }

    cout << "\nAge Group: " << groupName << "\n";
    cout << "------------------------------------------------------------\n";

    cout << left << setw(20) << "Mode of Transport"
        << setw(10) << "Count"
        << setw(20) << "Total Emission"
        << "Average\n";

    cout << "------------------------------------------------------------\n";

    if (carCount > 0)
        printEmissionRow("Car", carCount, carEmission);

    if (busCount > 0)
        printEmissionRow("Bus", busCount, busEmission);

    if (bicycleCount > 0)
        printEmissionRow("Bicycle", bicycleCount, bicycleEmission);

    if (walkingCount > 0)
        printEmissionRow("Walking", walkingCount, walkingEmission);

    if (schoolBusCount > 0)
        printEmissionRow("School Bus", schoolBusCount, schoolBusEmission);

    if (carpoolCount > 0)
        printEmissionRow("Carpool", carpoolCount, carpoolEmission);

    cout << "------------------------------------------------------------\n";

    cout << "Total Emission for Age Group: "
        << fixed << setprecision(2)
        << totalEmissionAgeGroup << " kg CO2\n";
}

void performCarbonAnalysis(LinkedList* list, const string& cityLabel)
{
    if (list->head == nullptr)
    {
        cout << "No data loaded.\n";
        return;
    }

    cout << "\n========== " << cityLabel << " CARBON ANALYSIS ==========\n";

    analyzeEmissions(list, 6, 17, "6-17 (Children & Teenagers)");
    analyzeEmissions(list, 18, 25, "18-25 (Young Adults)");
    analyzeEmissions(list, 26, 45, "26-45 (Working Adults Early)");
    analyzeEmissions(list, 46, 60, "46-60 (Working Adults Late)");
    analyzeEmissions(list, 61, 100, "61-100 (Senior Citizens)");

    double totalDatasetEmission = 0;
    ResidentNode* temp = list->head;

    while (temp != nullptr)
    {
        totalDatasetEmission += temp->DailyDistance *
            temp->CarbonEmissionFactor *
            temp->AverageDayPerMonth;

        temp = temp->next;
    }

    cout << "\nTOTAL EMISSION FOR DATASET: "
        << fixed << setprecision(2)
        << totalDatasetEmission << " kg CO2\n";
}