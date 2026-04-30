#ifndef LINKEDLISTSORTDISPLAY_HPP
#define LINKEDLISTSORTDISPLAY_HPP

#include "LinkedList.hpp"
#include <string>

int getSortMenuChoice();
void printSortResults(std::string algorithm, int comparisons, long long timeTaken, long long memory);
void runSortResults(LinkedList &list, std::string field);

#endif