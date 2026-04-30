#ifndef LINKEDLISTSORT_HPP
#define LINKEDLISTSORT_HPP

#include "LinkedList.hpp"
#include <string>
#include <iostream>

using std::string;

bool compare(ResidentNode *a, ResidentNode *b, string field);

ResidentNode *bubbleSort(LinkedList *, string field, int &comparisons);
ResidentNode *mergeSort(ResidentNode *head, string field, int &comparisons);
ResidentNode *merge(ResidentNode *left, ResidentNode *right, string field, int &comparisons);
ResidentNode *quickSort(ResidentNode *head, string field, int &comparisons);
ResidentNode *concatenate(ResidentNode *left, ResidentNode *middle, ResidentNode *right);

#endif