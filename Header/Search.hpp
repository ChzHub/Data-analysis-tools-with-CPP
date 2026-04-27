#ifndef SEARCH_HPP
#define SEARCH_HPP

#include "assignment.hpp"

ResidentNode *linear(ResidentNode *head, int key);
ResidentNode *interpolation(ResidentNode *head, int key);

int linear(int arr[], int n, int key);
int binary(int arr[], int left, int right, int key);
int interpolation(int arr[], int n, int key);

#endif