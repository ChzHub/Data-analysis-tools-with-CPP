#include "../../Header/LinkedListSearch.hpp"

ResidentNode *searchAgeGroup(ResidentNode *head, int minAge, int maxAge, int &comparisons, int &recordsFound)
{
    ResidentNode *curr = head;
    comparisons = 0;
    recordsFound = 0;

    while (curr != NULL)
    {
        comparisons++;
        if (curr->Age >= minAge && curr->Age <= maxAge)
        {
            recordsFound++;
        }
        curr = curr->next;
    }
    return NULL;
}

ResidentNode *searchTransport(ResidentNode *head, string mode, int &comparisons, int &recordsFound)
{
    ResidentNode *curr = head;
    comparisons = 0;
    recordsFound = 0;

    while (curr != NULL)
    {
        comparisons++;
        if (curr->ModeOfTransport == mode)
        {
            recordsFound++;
        }
        curr = curr->next;
    }
    return NULL;
}

ResidentNode *searchDistanceAbove(ResidentNode *head, double threshold, int &comparisons, int &recordsFound)
{
    ResidentNode *curr = head;
    comparisons = 0;
    recordsFound = 0;

    while (curr != NULL)
    {
        comparisons++;
        if (curr->DailyDistance > threshold)
        {
            recordsFound++;
        }
        curr = curr->next;
    }
    return NULL;
}
