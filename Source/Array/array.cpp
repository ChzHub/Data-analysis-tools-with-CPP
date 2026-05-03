#include "../../Header/Resident.hpp"

// ================= Dynamic Array =================

// Constructor
DynamicArray::DynamicArray()
{
    capacity = 10;
    size = 0;
    data = new Resident[capacity];
}

// Destructor
DynamicArray::~DynamicArray()
{
    delete[] data;
}

// Resize function
void DynamicArray::resize()
{
    capacity *= 2;
    Resident *newData = new Resident[capacity];

    for (int i = 0; i < size; i++)
    {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
}

// Add element
void DynamicArray::push_back(Resident r)
{
    if (size == capacity)
    {
        resize();
    }
    data[size++] = r;
}

// Get element
Resident DynamicArray::get(int index)
{
    return data[index];
}

// Get size
int DynamicArray::getSize()
{
    return size;
}

// ================= Helper Function =================

// Age grouping
int getAgeGroup(int age)
{
    if (age >= 6 && age <= 17)
        return 0;
    else if (age <= 25)
        return 1;
    else if (age <= 45)
        return 2;
    else if (age <= 60)
        return 3;
    else
        return 4;
}

// ================= Read CSV =================

DynamicArray readCSV(string filename)
{
    DynamicArray residents;
    ifstream file(filename);
    string line;

    if (!file)
    {
        cout << "Error opening file: " << filename << endl;
        return residents;
    }

    getline(file, line); // skip header

    while (getline(file, line))
    {
        stringstream ss(line);
        string temp;
        Resident r;

        getline(ss, r.Id, ',');

        getline(ss, temp, ',');
        r.Age = stoi(temp);

        getline(ss, r.ModeOfTransport, ',');

        getline(ss, temp, ',');
        r.DailyDistance = stod(temp);

        getline(ss, temp, ',');
        r.CarbonEmissionFactor = stod(temp);

        getline(ss, temp, ',');
        r.AverageDayPerMonth = stoi(temp);

        residents.push_back(r);
    }

    file.close();
    return residents;
}

// ================= Analysis Utility Functions for Linked List (Question 4) =================

void analyze(DynamicArray &residents, string cityName)
{
    const int GROUPS = 5;

    double totalEmission[GROUPS] = {0};
    int count[GROUPS] = {0};

    // Replace map with dynamic arrays per group
    string *modes[GROUPS];
    int *freq[GROUPS];
    int modeSize[GROUPS] = {0};
    int capacity[GROUPS];

    // initialize arrays for each group
    for (int i = 0; i < GROUPS; i++)
    {
        capacity[i] = 10;
        modes[i] = new string[capacity[i]];
        freq[i] = new int[capacity[i]];
    }

    string groupNames[5] = {
        "6-17", "18-25", "26-45", "46-60", "61-100"};

    cout << "\n========== " << cityName << " AGE GROUP ANALYSIS ==========\n";

    for (int i = 0; i < residents.getSize(); i++)
    {
        Resident r = residents.get(i);

        int group = getAgeGroup(r.Age);
        double emission = r.DailyDistance * r.CarbonEmissionFactor * r.AverageDayPerMonth;

        totalEmission[group] += emission;
        count[group]++;

        // search if mode exists in this group
        int index = -1;
        for (int j = 0; j < modeSize[group]; j++)
        {
            if (modes[group][j] == r.ModeOfTransport)
            {
                index = j;
                break;
            }
        }

        if (index == -1)
        {
            // resize if needed
            if (modeSize[group] == capacity[group])
            {
                capacity[group] *= 2;

                string *newModes = new string[capacity[group]];
                int *newFreq = new int[capacity[group]];

                for (int k = 0; k < modeSize[group]; k++)
                {
                    newModes[k] = modes[group][k];
                    newFreq[k] = freq[group][k];
                }

                delete[] modes[group];
                delete[] freq[group];

                modes[group] = newModes;
                freq[group] = newFreq;
            }

            // add new mode
            modes[group][modeSize[group]] = r.ModeOfTransport;
            freq[group][modeSize[group]] = 1;
            modeSize[group]++;
        }
        else
        {
            // update existing
            freq[group][index]++;
        }
    }

    //  Output results
    for (int i = 0; i < GROUPS; i++)
    {
        if (count[i] == 0)
        {
            continue;
        }

        string mostUsed = "";
        int maxCount = 0;

        for (int j = 0; j < modeSize[i]; j++)
        {
            if (freq[i][j] > maxCount)
            {
                maxCount = freq[i][j];
                mostUsed = modes[i][j];
            }
        }

        double avg = totalEmission[i] / count[i];

        cout << endl
             << string(50, '-') << endl;
        cout << "Age Group: " << groupNames[i] << endl;
        cout << string(50, '-') << endl;
        cout << "Most preferred mode of transport: " << mostUsed << endl;
        cout << "Total carbon emission: " << totalEmission[i] << " kg CO2\n";
        cout << "Average emission per resident: " << avg << " kg CO2\n";
    }

    // free memory
    for (int i = 0; i < GROUPS; i++)
    {
        delete[] modes[i];
        delete[] freq[i];
    }
}

// ================= Carbon Emission Analysis (Question 5)=================
void carbonAnalysis(DynamicArray &residents, string cityName)
{
    const int GROUPS = 5;

    string groupNames[5] = {
        "6-17 (Children & Teenagers)",
        "18-25 (University Students)",
        "26-45 (Working Adults Early)",
        "46-60 (Working Adults Late)",
        "61-100 (Senior Citizens)"};

    cout << "\n========== " << cityName << " CARBON ANALYSIS ==========\n";

    // Calculate dataset total ONCE
    double datasetTotal = 0;
    for (int i = 0; i < residents.getSize(); i++)
    {
        Resident r = residents.get(i);
        datasetTotal += r.DailyDistance * r.CarbonEmissionFactor * r.AverageDayPerMonth;
    }

    for (int g = 0; g < GROUPS; g++)
    {

        // Dynamic arrays
        int capacity = 10;
        int modeSize = 0;

        string *modes = new string[capacity];
        int *counts = new int[capacity];
        double *totals = new double[capacity];

        int groupResidents = 0;

        for (int i = 0; i < residents.getSize(); i++)
        {
            Resident r = residents.get(i);

            if (getAgeGroup(r.Age) == g)
            {
                double emission = r.DailyDistance * r.CarbonEmissionFactor * r.AverageDayPerMonth;

                // search if mode already exists
                int index = -1;
                for (int j = 0; j < modeSize; j++)
                {
                    if (modes[j] == r.ModeOfTransport)
                    {
                        index = j;
                        break;
                    }
                }

                if (index == -1)
                {
                    // Resize if needed
                    if (modeSize == capacity)
                    {
                        capacity *= 2;

                        string *newModes = new string[capacity];
                        int *newCounts = new int[capacity];
                        double *newTotals = new double[capacity];

                        for (int k = 0; k < modeSize; k++)
                        {
                            newModes[k] = modes[k];
                            newCounts[k] = counts[k];
                            newTotals[k] = totals[k];
                        }

                        delete[] modes;
                        delete[] counts;
                        delete[] totals;

                        modes = newModes;
                        counts = newCounts;
                        totals = newTotals;
                    }

                    // Add new mode
                    modes[modeSize] = r.ModeOfTransport;
                    counts[modeSize] = 1;
                    totals[modeSize] = emission;
                    modeSize++;
                }
                else
                {
                    // Update existing mode
                    counts[index]++;
                    totals[index] += emission;
                }

                groupResidents++;
            }
        }

        if (groupResidents == 0)
        {
            delete[] modes;
            delete[] counts;
            delete[] totals;
            continue;
        }

        cout << "\nAge Group: " << groupNames[g] << endl;
        cout << "-------------------------------------------------------------\n";
        cout << left << setw(20) << "Mode of Transport"
             << setw(10) << "Count"
             << setw(20) << "Total Emission"
             << setw(10) << "Average" << endl;

        double groupTotal = 0;

        for (int i = 0; i < modeSize; i++)
        {
            string mode = modes[i];
            int c = counts[i];
            double total = totals[i];
            double avg = total / c;

            groupTotal += total;

            cout << left << setw(20) << mode
                 << setw(10) << c
                 << setw(20) << total
                 << setw(10) << avg << endl;
        }

        cout << "-------------------------------------------------------------\n";
        cout << "Total Emission for Age Group: " << groupTotal << " kg CO2\n";

        // Prevent memory leak
        delete[] modes;
        delete[] counts;
        delete[] totals;
    }

    cout << "\nTOTAL EMISSION FOR DATASET: " << datasetTotal << " kg CO2\n";
}