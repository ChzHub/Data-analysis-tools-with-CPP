#ifndef LINKEDLISTSEARCH_HPP
#define LINKEDLISTSEARCH_HPP

#include "LinkedList.hpp"
#include <string>
using std::string;

LinkedList searchAgeGroup(ResidentNode* head, int minAge, int maxAge, int& comparisons);
LinkedList searchTransport(ResidentNode* head, string mode, int& comparisons);
LinkedList searchDistance(ResidentNode* head, double threshold, int condition, int& comparisons);

#endif
