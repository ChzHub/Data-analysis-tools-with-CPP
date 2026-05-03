#include "../../Header/Resident.hpp"

void displayQ5(string data, string title)
{

    DynamicArray array = readCSV(data);
    // ================= Question 5 =================
    carbonAnalysis(array, title);
}

void displayQ5FromArray(Resident *array, int size, string title)
{
    DynamicArray residents;
    for (int i = 0; i < size; i++)
    {
        residents.push_back(array[i]);
    }
    carbonAnalysis(residents, title);
}