#ifndef SORT_HPP
#define SORT_HPP

#include "assignment.hpp"
#include <string>
#include <iostream>

bool compare(ResidentNode *a, ResidentNode *b, std::string field);

void bubbleSort(int arr[], int n);

void mergeSort(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);

void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);

void insertionSort(int arr[], int n);

ResidentNode *mergeSort(ResidentNode *head, std::string field);
ResidentNode *merge(ResidentNode *left, ResidentNode *right, std::string field);

ResidentNode *insertionSort(ResidentNode *head, std::string field);
ResidentNode *concatenate(ResidentNode *left, ResidentNode *middle, ResidentNode *right);
#endif
