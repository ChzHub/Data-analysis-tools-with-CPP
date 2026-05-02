#include "../../Header/LinkedListSearch.hpp"

// Search residents within an age range
LinkedList searchAgeGroup(ResidentNode *head, int minAge, int maxAge, int &comparisons)
{
    LinkedList match;
    ResidentNode *curr = head;
    comparisons = 0;

    while (curr != NULL)
    {
        comparisons++;

        // Check if age is within range
        if (curr->Age >= minAge && curr->Age <= maxAge)
        {
            match.InsertAtTail(curr->Id,
                               curr->ModeOfTransport,
                               curr->Age,
                               curr->AverageDayPerMonth,
                               curr->DailyDistance,
                               curr->CarbonEmissionFactor);
        }
        curr = curr->next;
    }
    return match;
}

// Search by exact transport mode
LinkedList searchTransport(ResidentNode *head, string mode, int &comparisons)
{
    LinkedList match;
    ResidentNode *curr = head;
    comparisons = 0;

    while (curr != NULL)
    {
        comparisons++;

        // Match transport type
        if (curr->ModeOfTransport == mode)
        {
            match.InsertAtTail(curr->Id,
                               curr->ModeOfTransport,
                               curr->Age,
                               curr->AverageDayPerMonth,
                               curr->DailyDistance,
                               curr->CarbonEmissionFactor);
        }
        curr = curr->next;
    }
    return match;
}

// Search by distance threshold
LinkedList searchDistance(ResidentNode *head, double threshold, int condition, int &comparisons)
{
    LinkedList match;
    ResidentNode *curr = head;
    comparisons = 0;

    while (curr != NULL)
    {
        comparisons++;

        // Condition 1: greater than threshold, Condition 2: less than
        if ((condition == 1 && curr->DailyDistance > threshold) ||
            (condition == 2 && curr->DailyDistance < threshold))
        {
            match.InsertAtTail(curr->Id,
                               curr->ModeOfTransport,
                               curr->Age,
                               curr->AverageDayPerMonth,
                               curr->DailyDistance,
                               curr->CarbonEmissionFactor);
        }

        curr = curr->next;
    }

    return match;
}