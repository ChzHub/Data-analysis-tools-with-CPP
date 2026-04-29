#include "Search.hpp"

ResidentNode *linear(ResidentNode *head, int key)
{
    ResidentNode *curr = head;

    while (curr != NULL)
    {
        if (curr->Age == key)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
