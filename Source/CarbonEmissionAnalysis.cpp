#define _CRT_SECURE_NO_WARNINGS
#include "../Header/assignment.hpp"   // Use existing LinkedList and Resident
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

// ========== Global Helper Functions ==========

// Load data from CSV file into the given LinkedList object (tail insertion to preserve order)
bool loadFromCSV(LinkedList& list, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filename << endl;
        return false;
    }

    string line;
    getline(file, line); // Skip header line

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        string id, mode;
        int age, days;
        double dist, factor;

        // Parse CSV line: ResidentID,Age,ModeOfTransport,DailyDistance,CarbonEmissionFactor,AverageDayPerMonth
        getline(ss, token, ','); id = token;
        getline(ss, token, ','); age = stoi(token);
        getline(ss, token, ','); mode = token;
        getline(ss, token, ','); dist = stod(token);
        getline(ss, token, ','); factor = stod(token);
        getline(ss, token, ','); days = stoi(token);

        // Insert at the tail of the linked list
        list.InsertAtTail(id, mode, age, days, dist, factor);
    }

    file.close();
    cout << "Successfully loaded " << filename << " (" << list.getSize() << " records)\n";
    return true;
}

// Return city label based on CSV dataset name
string getCityLabel(const string& filename) {
    if (filename.find("cityA") != string::npos) return "City A (Metropolitan City)";
    if (filename.find("cityB") != string::npos) return "City B (University Town)";
    if (filename.find("cityC") != string::npos) return "City C (Suburban/Rural Area)";
    return filename;
}

// Perform carbon emission analysis for a specified age group (directly traverse the public head member of LinkedList)
void analyzeEmissions(LinkedList& list, int minAge, int maxAge, const string& groupName) {
    int bicycleCount = 0, walkingCount = 0, schoolBusCount = 0, carpoolCount = 0, carCount = 0, busCount = 0;
    double bicycleEmission = 0, walkingEmission = 0, schoolBusEmission = 0, carpoolEmission = 0, carEmission = 0, busEmission = 0;
    int totalResidents = 0;
    double totalEmissionAgeGroup = 0;

    Resident* temp = list.head;   // Directly access public head
    while (temp != nullptr) {
        if (temp->Age >= minAge && temp->Age <= maxAge) {
            totalResidents++;
            double emission = temp->DailyDistance * temp->CarbonEmissionFactor * temp->AverageDayPerMonth;
            totalEmissionAgeGroup += emission;

            if (temp->ModeOfTransport == "Bicycle") { bicycleCount++; bicycleEmission += emission; }
            else if (temp->ModeOfTransport == "Walking") { walkingCount++; walkingEmission += emission; }
            else if (temp->ModeOfTransport == "School Bus") { schoolBusCount++; schoolBusEmission += emission; }
            else if (temp->ModeOfTransport == "Carpool") { carpoolCount++; carpoolEmission += emission; }
            else if (temp->ModeOfTransport == "Car") { carCount++; carEmission += emission; }
            else if (temp->ModeOfTransport == "Bus") { busCount++; busEmission += emission; }
        }
        temp = temp->next;
    }

    // Output table
    cout << "----------------------------------------------------------------------\n";
    cout << "Age Group: " << groupName << "\n";
    cout << "----------------------------------------------------------------------\n";
    cout << left << setw(20) << "Mode of Transport"
        << setw(10) << "Count"
        << setw(25) << "Total Emission (kg CO2)"
        << "Average per Resident\n";
    cout << "----------------------------------------------------------------------\n";

    auto printRow = [](const string& mode, int count, double totalEmission) {
        double avg = (count == 0) ? 0 : (totalEmission / count);
        cout << left << setw(20) << mode
            << setw(10) << count
            << setw(25) << totalEmission
            << avg << "\n";
        };

    if (bicycleCount > 0) printRow("Bicycle", bicycleCount, bicycleEmission);
    if (walkingCount > 0) printRow("Walking", walkingCount, walkingEmission);
    if (schoolBusCount > 0) printRow("School Bus", schoolBusCount, schoolBusEmission);
    if (carpoolCount > 0) printRow("Carpool", carpoolCount, carpoolEmission);
    if (carCount > 0) printRow("Car", carCount, carEmission);
    if (busCount > 0) printRow("Bus", busCount, busEmission);

    cout << "----------------------------------------------------------------------\n";
    cout << "Total Emission for Age Group: " << totalEmissionAgeGroup << " kg CO2\n";
    cout << "Total Residents in this age group: " << totalResidents << "\n";
    cout << "----------------------------------------------------------------------\n\n";
}

// ========== main function ==========
int main() {
    // CSV file paths (relative to working directory, usually the .exe directory)
    // If CSV files are placed in ./Source/Data/, adjust according to actual situation
    string files[] = {
        "Data/dataset1-cityA.csv",
        "Data/dataset2-cityB.csv",
        "Data/dataset3-cityC.csv"
    };

    for (const string& file : files) {
        LinkedList dataset;  // Create a new linked list object for each city
        if (!loadFromCSV(dataset, file)) {
            continue;   // Skip if the file cannot be opened
        }

        cout << "\n=============== " << getCityLabel(file) << " ===============\n\n";

        // Analyze all age groups
        analyzeEmissions(dataset, 6, 17, "6-17 (Children & Teenagers)");
        analyzeEmissions(dataset, 18, 25, "18-25 (University Students / Young Adults)");
        analyzeEmissions(dataset, 26, 45, "26-45 (Working Adults - Early Career)");
        analyzeEmissions(dataset, 46, 60, "46-60 (Working Adults - Late Career)");
        analyzeEmissions(dataset, 61, 100, "61-100 (Senior Citizens / Retirees)");

        // The dataset object will automatically call the destructor when it goes out of scope
    }

    return 0;
}