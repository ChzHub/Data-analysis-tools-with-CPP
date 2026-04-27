#ifndef SORT_HPP
#define SORT_HPP

#include "assignment.hpp"

void bubbleSort(int arr[], int n);

void mergeSort(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);

void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);

void insertionSort(int arr[], int n);

void bubbleSort(Resident* head);

Resident* mergeSort(Resident* head);
Resident* merge(Resident* left, Resident* right);

#endif