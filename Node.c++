#include <string>
#include <iostream>
using namespace std;

struct Node
{
public:
    string Id, ModeOfTransport;
    int Age, AverageDayPerMonth;
    double DailyDistance, CarbonEmissionFactor;
    Node *next = nullptr;

    Node()
    {
        Id = "";
        ModeOfTransport = "";
        Age = 0;
        AverageDayPerMonth = 0;
        DailyDistance = 0.0;
        CarbonEmissionFactor = 0.0;
        next = NULL;
    }

    Node(string Id, string ModeOfTransport, int Age, int AverageDayPerMonth, double DailyDistance, double CarbonEmissionFactor)
    {
        this->Id = Id;
        this->ModeOfTransport = ModeOfTransport;
        this->Age = Age;
        this->AverageDayPerMonth = AverageDayPerMonth;
        this->DailyDistance = DailyDistance;
        this->CarbonEmissionFactor = CarbonEmissionFactor;
        this->next = nullptr;
    }

    Node(string Id)
    {
        this->Id = Id;
        ModeOfTransport = "";
        Age = 0;
        AverageDayPerMonth = 0;
        DailyDistance = 0.0;
        CarbonEmissionFactor = 0.0;
        next = NULL;
    }
};