#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Node.c++"

using namespace std;

class LinkedList
{
public:
    Node *head = nullptr;
    string line;

    ~LinkedList()
    {
        delete head;
        cout << "Delete successful";
    }

    void InsertAtHead(string Id)
    {
        Node *node = new Node(Id);
        if (head == NULL)
        {
            head = node;
            return;
        }

        node->next = head;
        head = node;
    }

    void InsertAtTail(string Id)
    {
        Node *curr = head;

        while (curr->next != NULL)
        {
            curr = curr->next;
        }

        Node *node = new Node(Id);
        curr->next = node;
    }

    void InsertAtHead(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
    {
        Node *node = new Node(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);

        if (head == NULL)
        {
            head = node;
            return;
        }

        node->next = head;
        head = node;
    }

    void InsertAtTail(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
    {
        Node *curr = head;

        Node *node = new Node(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
        if (head == NULL)
        {
            head = node;
            return;
        }

        while (curr->next != NULL)
        {
            curr = curr->next;
        }

        curr->next = node;
    };

    void toString()
    {
        Node *curr = head;

        while (curr != NULL)
        {
            cout << curr->Id << " With Age: " << curr->Age << "    ";
            curr = curr->next;
        }
    }

    int getLength()
    {
        int len = 0;
        Node *curr = head;

        while (curr != NULL)
        {
            len++;
            curr = curr->next;
        }
        return len;
    }

    void BubbleSort()
    {
        int len = getLength();
        int itr = 0;
        while (itr < len)
        {
            Node *curr = head;
            Node *prev = head;
            bool swapped = false;

            while (curr->next != NULL)
            {
                Node *next = curr->next;

                if (curr->Age > next->Age)
                {
                    swapped = true;
                    if (curr == head)
                    {
                        curr->next = next->next;
                        next->next = curr;
                        prev = next;
                        head = prev;
                    }
                    else
                    {
                        curr->next = next->next;
                        next->next = curr;
                        prev = next;
                    }

                    continue;
                }
                prev = curr;
                curr = curr->next;
                toString();
                cout << "Iteration: " << itr << endl;
            }

            if (!swapped)
            {
                break;
            }

            itr++;
        }
    }
};

int main()
{
    LinkedList list;
    ifstream file("dataset1-cityA.csv");
    string line, header;

    getline(file, header);
    while (getline(file, line))
    {
        istringstream iss(line);
        char del = ',';
        string Id, ModeOfTransport, placeholder;
        int Age, AverageDayPerMonth;
        double DailyDistance, CarbonEmissionFactor;

        getline(iss, Id, del);

        getline(iss, placeholder, del);
        Age = stoi(placeholder);

        getline(iss, ModeOfTransport, del);

        getline(iss, placeholder, del);
        DailyDistance = stod(placeholder);

        getline(iss, placeholder, del);
        CarbonEmissionFactor = stod(placeholder);

        getline(iss, placeholder, del);
        AverageDayPerMonth = stoi(placeholder);

        list.InsertAtTail(Id, ModeOfTransport, Age, AverageDayPerMonth, DailyDistance, CarbonEmissionFactor);
    }

    list.BubbleSort();

    // list.InsertAtHead("A001");
    // list.InsertAtHead("A002");
    // list.InsertAtTail("A003");
}