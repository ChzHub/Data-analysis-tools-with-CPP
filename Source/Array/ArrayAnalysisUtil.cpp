#include "../../Header/Resident.hpp"

void displayQ4(string data, string title)
{

    // Read datasets
    DynamicArray array = readCSV(data);

    // ================= Question 4 =================
    analyze(array, title);
}

void displayQ4FromArray(Resident *array, int size, string title)
{
    // Convert the array to DynamicArray or analyze it directly.
    DynamicArray residents;
    for (int i = 0; i < size; i++)
    {
        residents.push_back(array[i]);
    }
    analyze(residents, title);
}
