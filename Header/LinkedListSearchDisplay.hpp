#ifndef LINKEDLIST_SEARCH_DISPLAY_HPP
#define LINKEDLIST_SEARCH_DISPLAY_HPP

#include <string>
#include "LinkedListSort.hpp"
#include "LinkedListSearch.hpp"

using namespace std;

int getSearchChoice();
void getSearchCriteria(int choice, int &minAge, int &maxAge, string &mode, double &threshold, int &condition);
void printSearchResults(string title, int records, int comparisons, long double timeTaken, long long memory);
void printSearchTable(LinkedList &list, string label);
void runSearchResult(LinkedList &list, int choice);

#endif