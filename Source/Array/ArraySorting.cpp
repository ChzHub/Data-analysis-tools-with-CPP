#include "../../Header/Resident.h"

// copy file
Resident *copyArray(Resident source[], int size)
{
	Resident *dest = new Resident[size];

	for (int i = 0; i < size; i++)
	{
		dest[i] = source[i];
	}

	return dest;
}

long long sortComparisons = 0;
void resetSortComparisons()
{
	sortComparisons = 0;
}
long long getSortComparison()
{
	return sortComparisons;
}

// compare function
int compare(Resident a, Resident b, int sortField)
{
	sortComparisons++;

	switch (sortField)
	{
	case 1: // Age
		return a.Age - b.Age;
	case 2: // daily distance
		if (a.DailyDistance > b.DailyDistance)
			return 1;
		if (a.DailyDistance < b.DailyDistance)
			return -1;
		return 0;
	case 3: // emission factor
		if (a.CarbonEmissionFactor > b.CarbonEmissionFactor)
			return 1;
		if (a.CarbonEmissionFactor < b.CarbonEmissionFactor)
			return -1;
		return 0;
	case 4: // mode of transport
		if (a.ModeOfTransport > b.ModeOfTransport)
			return 1;
		if (a.ModeOfTransport < b.ModeOfTransport)
			return -1;
		return 0;
	default:
		cout << "Invalid Sorting Field!" << endl;
		return 0;
	}
}

void bubbleSort(Resident *array, int size, int sortField)
{
	for (int i = 0; i < size - 1; i++)
	{
		bool isSwapped = false;

		for (int j = 0; j < size - 1 - i; j++)
		{
			if (compare(array[j], array[j + 1], sortField) > 0)
			{
				Resident temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
				isSwapped = true;
			}
		}
		if (!isSwapped)
			break;
	}
}
AttributeResult BubbleResult(Resident temp[], int size, int sortField)
{
	AttributeResult result;

	resetSortComparisons();

	auto start = high_resolution_clock::now();
	bubbleSort(temp, size, sortField);

	auto end = high_resolution_clock::now();

	result.count = size;
	result.comparisons = getSortComparison();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
	result.indices = nullptr;
	result.memoryBytes = sizeof(Resident) * size;

	return result;
}
AttributeResult MergeResult(Resident temp[], int left, int right, int sortField)
{
	AttributeResult result;

	resetSortComparisons();

	auto start = high_resolution_clock::now();
	mergeSort(temp, left, right, sortField);

	auto end = high_resolution_clock::now();

	result.count = right + 1;
	result.comparisons = getSortComparison();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
	result.indices = nullptr;
	result.memoryBytes = sizeof(Resident) * (right + 1) * 2; // Merging requires an additional array.

	return result;
}
AttributeResult QuickResult(Resident temp[], int left, int right, int sortField)
{
	AttributeResult result;

	resetSortComparisons();

	auto start = high_resolution_clock::now();

	quickSort(temp, left, right, sortField);

	auto end = high_resolution_clock::now();

	result.count = right + 1;
	result.comparisons = getSortComparison();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
	result.indices = nullptr;
	result.memoryBytes = sizeof(Resident) * (right + 1);

	return result;
}

void mergeCompare(Resident *array, int left, int mid, int right, int sortField)
{
	int n1 = mid - left + 1; // the number of elements in left half
	int n2 = right - mid;	 // the number of elements in right half

	Resident *lArr = new Resident[n1];
	Resident *rArr = new Resident[n2];

	for (int i = 0; i < n1; i++)
		lArr[i] = array[i + left];
	for (int j = 0; j < n2; j++)
		rArr[j] = array[j + mid + 1];

	int i = 0, j = 0, k = left;
	while (i < n1 && j < n2)
	{
		if (compare(lArr[i], rArr[j], sortField) <= 0)
		{
			array[k] = lArr[i]; // if lArr[i] < rArr[j], take the left element
			i++;
		}
		else
		{
			array[k] = rArr[j];
			j++; // if lArr[i] < rArr[j], take the right element
		}
		k++;
	}

	// when lArr[i] > rArr[highest], the left array have lArr[i] ~ lArr[highest] elements
	while (i < n1)
	{
		array[k] = lArr[i];
		i++;
		k++;
	}
	while (j < n2)
	{
		array[k] = rArr[j];
		j++;
		k++;
	}

	delete[] lArr;
	delete[] rArr;
}
void mergeSort(Resident *array, int left, int right, int sortField)
{

	if (left < right)
	{
		int mid = left + (right - left) / 2;
		mergeSort(array, left, mid, sortField);
		mergeSort(array, mid + 1, right, sortField);
		mergeCompare(array, left, mid, right, sortField);
	}
}

int partition(Resident *array, int low, int high, int sortField)
{

	Resident pivot = array[high];
	int i = low - 1;

	for (int j = low; j < high; j++)
	{
		if (compare(array[j], pivot, sortField) <= 0)
		{
			i++;
			Resident temp = array[i];
			array[j] = array[j];
			array[j] = temp;
		}
	}
	Resident temp = array[i + 1];
	array[i + 1] = array[high];
	array[high] = temp;
	return i + 1;
}
void quickSort(Resident *array, int low, int high, int sortField)
{
	if (low < high)
	{
		int pi = partition(array, low, high, sortField);

		quickSort(array, low, pi - 1, sortField);  // left
		quickSort(array, pi + 1, high, sortField); // right
	}
}

void printSortResult(const AttributeResult &result, Resident array[])
{
	cout << endl;

	if (result.count == 0)
	{
		return;
	}

	cout << "Number    ID     Age    Mode od Transport      Daily of Distence(km)  Carbon Emission Factor    Days Per Month    " << endl;

	int displayCount = (result.count < 10) ? result.count : 10;
	for (int i = 0; i < displayCount; i++)
	{
		cout << " " << setw(3) << (i + 1)
			 << setw(9) << array[i].Id
			 << setw(7) << array[i].Age
			 << setw(15) << array[i].ModeOfTransport
			 << setw(25) << fixed << setprecision(2) << array[i].DailyDistance
			 << setw(24) << fixed << setprecision(4) << array[i].CarbonEmissionFactor
			 << setw(20) << array[i].AverageDayPerMonth << endl;
	}

	if (result.count > 10)
	{
		cout << (result.count - 10) << " record not display" << endl;
	}
}
