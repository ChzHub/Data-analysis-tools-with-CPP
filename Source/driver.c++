#include "LinkedListAnalysisUtil.c++"

int main()
{
    // LinkedList *testing = new LinkedList;
    // testing->InsertAtHead("A001", 1);
    // testing->InsertAtHead("A002", 2);
    // testing->InsertAtHead("A003", 3);
    // testing->InsertAtHead("A004", 4);
    // testing->InsertAtHead("A005", 5);

    // testing->head = testing->mergeSort(testing->head);
    // testing->toString();

    /*=====================================================================================================================
        1. Program Implementation
      =====================================================================================================================
    */

    LinkedList *myList = new LinkedList();
    PopulateList(myList, "Data/dataset1-cityA.csv");
    PopulateList(myList, "Data/dataset2-cityB.csv");
    PopulateList(myList, "Data/dataset3-cityc.csv");

    // Sort the list
    myList->BubbleSort();

    /*=====================================================================================================================
        2. Age Group Categorization
      =====================================================================================================================
    */

    // Children & Teenager
    LinkedList *teenagerList = AgeGroupCategorisation(myList, 6, 17);
    printAgeGroupDetails(teenagerList, "Age Group 6 - 17 (Children & Teenagers): ");

    // University Students / Young Adults
    LinkedList *uniStudList = AgeGroupCategorisation(myList, 18, 25);
    printAgeGroupDetails(uniStudList, "Age Group 18-25 (University Students / Young Adults): ");

    // Working Adults (Early Career)
    LinkedList *earlyWorkingAdult = AgeGroupCategorisation(myList, 26, 45);
    printAgeGroupDetails(earlyWorkingAdult, "Age Group 26-45 (Working Adults (Early Career)): ");

    // Working Adults (Late Career)
    LinkedList *lateWorkingAdult = AgeGroupCategorisation(myList, 46, 60);
    printAgeGroupDetails(lateWorkingAdult, "Age Group 46-60 (Working Adult (Late Career)): ");

    // Working Adults (Early Career)
    LinkedList *senior = AgeGroupCategorisation(myList, 61, 100);
    printAgeGroupDetails(senior, "Age Group 61-100 (Senior): ");
}