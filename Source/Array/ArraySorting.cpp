#include "../../Header/Resident.hpp"

// Function to copy array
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

// Predicate function to return condition on runtime based on sortField
int compare(Resident a, Resident b, int sortField)
{
	// Increment number of comparisons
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

// Function for bubble sort
void bubbleSort(Resident *array, int size, int sortField)
{
	// Loop for each iteration
	for (int i = 0; i < size - 1; i++)
	{
		// Set isSwapped to false
		bool isSwapped = false;

		// Loop for each elements
		for (int j = 0; j < size - 1 - i; j++)
		{
			/*Compare current element with its subsequent element,
			  Swap if the next element is less than the current element
			*/
			if (compare(array[j], array[j + 1], sortField) > 0)
			{
				//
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

void mergeCompare(Resident *array, int left, int mid, int right, int sortField)
{
	int n1 = mid - left + 1; // the number of elements in left half
	int n2 = right - mid;	 // the number of elements in right half

	// Declare left and right containers for storage
	Resident *lArr = new Resident[n1];
	Resident *rArr = new Resident[n2];

	// Copy the values into the containers
	for (int i = 0; i < n1; i++)
		lArr[i] = array[i + left];
	for (int j = 0; j < n2; j++)
		rArr[j] = array[j + mid + 1];

	// Declare three counters for left, left, and main container
	int i = 0, j = 0, k = left;

	// Loop while the counter is less than the container size
	while (i < n1 && j < n2)
	{

		if (compare(lArr[i], rArr[j], sortField) <= 0)
		{
			array[k] = lArr[i]; // if lArr[i] < rArr[j], take the left element, then increment left container
			i++;
		}
		else
		{
			array[k] = rArr[j];
			j++; // if lArr[i] < rArr[j], take the right element, then increment right container
		}

		k++; // Increment main container counter
	}

	// when lArr[i] > rArr[highest], the left array have lArr[i] ~ lArr[highest] elements
	while (i < n1)
	{
		array[k] = lArr[i];
		i++;
		k++;
	}

	// While there exists values in the right container, copy into the main container
	while (j < n2)
	{
		array[k] = rArr[j];
		j++;
		k++;
	}

	// Release the used memories
	delete[] lArr;
	delete[] rArr;
}

void mergeSort(Resident *array, int left, int right, int sortField)
{

	// If left is less than right, split and merge
	if (left < right)
	{
		int mid = left + (right - left) / 2;
		mergeSort(array, left, mid, sortField);
		mergeSort(array, mid + 1, right, sortField);
		mergeCompare(array, left, mid, right, sortField);
	}
}

// Function to split
int partition(Resident *array, int low, int high, int sortField, int depth, int &maxDepth)
{
	// Select the currently highest element as the pivot
	Resident pivot = array[high];
	Resident temp;

	// Declare i variable to keep track of the right position of pivot found so far
	int i = low - 1;

	// Traverse from arr[low] until arr[high]
	for (int j = low; j < high; j++)
	{
		/* Get condition based on the selected criteria and
		   identify if the current value is less than or equals to the pivot
		*/
		if (compare(array[j], pivot, sortField) <= 0)
		{
			i++; // Increment index

			// Swap current element into the correct position
			temp = array[i];
			array[i] = array[j];
			array[j] = temp;
		}
	}

	// Place pivot in its correct sorted position
	// (right after the last smaller element)
	temp = array[i + 1];
	array[i + 1] = array[high];
	array[high] = temp;

	// If current depth is larger than maxDepth, make it the new maxDepth
	if (depth > maxDepth)
	{
		maxDepth = depth;
	}

	// Return the pivot index
	return i + 1;
}

// QuickSort function
void quickSort(Resident *array, int low, int high, int sortField, int depth, int &maxDepth)
{

	// If there is more than one element
	if (low < high)
	{
		// Partition the array and get pivot index
		int pi = partition(array, low, high, sortField, depth, maxDepth);

		// Recursively sort elements before pivot
		quickSort(array, low, pi - 1, sortField, depth + 1, maxDepth);

		// Recursively sort elements after pivot
		quickSort(array, pi + 1, high, sortField, depth + 1, maxDepth);
	}
}

//============================= Result Section =============================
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
	result.memoryBytes = sizeof(bool) + sizeof(Resident) + sizeof(int) * 2;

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
	result.memoryBytes = sizeof(Resident) * (right + 1);

	return result;
}
AttributeResult QuickResult(Resident temp[], int left, int right, int sortField)
{
	AttributeResult result;

	resetSortComparisons();

	int maxDepth = 0;

	auto start = high_resolution_clock::now();

	quickSort(temp, left, right, sortField, 0, maxDepth);

	auto end = high_resolution_clock::now();

	result.count = right + 1;
	result.comparisons = getSortComparison();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
	result.indices = nullptr;
	result.memoryBytes = maxDepth * ((sizeof(int) * 2) + (sizeof(Resident) * 2));

	return result;
}
