#include "../../Header/Search.hpp"

ResidentNode *searchAgeGroup(ResidentNode *head, int minAge, int maxAge)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->Age >= minAge && curr->Age <= maxAge)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

ResidentNode *searchTransport(ResidentNode *head, string mode)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->ModeOfTransport == mode)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

ResidentNode *searchDistanceAbove(ResidentNode *head, double threshold)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->DailyDistance > threshold)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
