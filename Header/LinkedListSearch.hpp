#ifndef LINKEDLISTSEARCH_HPP
#define LINKEDLISTSEARCH_HPP

#include "LinkedList.hpp"
#include <string>
using std::string;

ResidentNode* searchAgeGroup(ResidentNode* head, int minAge, int maxAge);
ResidentNode* searchTransport(ResidentNode* head, string mode);
ResidentNode* searchDistanceAbove(ResidentNode* head, double threshold);

#endif