#include "Resident.h"

void displayQ4(string data, string title){
    
    // Read datasets
    DynamicArray array = readCSV(data);


    // ================= Question 4 =================
    analyze(array, title);
}
void displayQ5(string data, string title) {

    DynamicArray array = readCSV(data);
    // ================= Question 5 =================
    carbonAnalysis(array, title);

}

void displayQ4FromArray(Resident* array, int size, string title) {
    // Convert the array to DynamicArray or analyze it directly.
    DynamicArray residents;
    for (int i = 0; i < size; i++) {
        residents.push_back(array[i]);
    }
    analyze(residents, title);
}

void displayQ5FromArray(Resident* array, int size, string title) {
    DynamicArray residents;
    for (int i = 0; i < size; i++) {
        residents.push_back(array[i]);
    }
    carbonAnalysis(residents, title);
}