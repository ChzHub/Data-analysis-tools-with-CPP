#ifndef SEARCH_HPP
#define SEARCH_HPP

#include "assignment.hpp"

Resident* linear(Resident* head, int key);
Resident* interpolation(Resident* head, int key);

int linear(int arr[], int n, int key);
int binary(int arr[], int left, int right, int key);
int interpolation(int arr[], int n, int key);

#endif