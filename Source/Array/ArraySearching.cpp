#include "../../Header/Resident.h"

// unsort searching algorithm -- linear
AttributeResult unsortLinearSearchByAge(Resident *array, int size, int minAge, int maxAge)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	int finalCount = 0;
	for (int i = 0; i < size; i++)
	{
		result.comparisons++;

		if (array[i].Age >= minAge && array[i].Age <= maxAge)
		{
			finalCount++;
		}
	}
	if (finalCount == 0)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// store into AttributeResult
	result.count = finalCount;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	int index = 0;
	for (int i = 0; i < size; i++)
	{
		if (array[i].Age >= minAge && array[i].Age <= maxAge)
		{
			result.indices[index++] = i;
		}
	}
	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}

AttributeResult unsortLinearSearchByMode(Resident *array, int size, string mode)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	int finalCount = 0;
	for (int i = 0; i < size; i++)
	{
		result.comparisons++;
		if (array[i].ModeOfTransport == mode)
		{
			finalCount++;
		}
	}

	if (finalCount == 0)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// store into AttributeResult
	result.count = finalCount;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	int index = 0;
	for (int i = 0; i < size; i++)
	{
		if (array[i].ModeOfTransport == mode)
		{
			result.indices[index++] = i;
		}
	}
	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}

AttributeResult unsortLinearSearchByDistance(Resident *array, int size, double threshold, bool greaterThan)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	int finalCount = 0;
	for (int i = 0; i < size; i++)
	{
		result.comparisons++;

		if (greaterThan)
		{
			if (array[i].DailyDistance > threshold)
				finalCount++;
		}
		else
		{
			if (array[i].DailyDistance < threshold)
				finalCount++;
		}
	}

	if (finalCount == 0)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// store into AttributeResult
	result.count = finalCount;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	int index = 0;
	for (int i = 0; i < size; i++)
	{
		if (greaterThan)
		{
			if (array[i].DailyDistance > threshold)
				result.indices[index++] = i;
		}
		else
		{
			if (array[i].DailyDistance < threshold)
				result.indices[index++] = i;
		}
	}

	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}

// sorted searching algorithm -- linear
AttributeResult sortedLinearSearchByAge(Resident *array, int size, int minAge, int maxAge)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	int finalCount = 0;
	for (int i = 0; i < size; i++)
	{

		if (array[i].Age > maxAge)
		{
			break;
		}

		result.comparisons++;

		if (array[i].Age >= minAge && array[i].Age <= maxAge)
		{
			finalCount++;
		}
	}
	if (finalCount == 0)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// store into AttributeResult
	result.count = finalCount;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	int index = 0;
	for (int i = 0; i < size; i++)
	{
		if (array[i].Age > maxAge)
		{
			break;
		}

		if (array[i].Age >= minAge && array[i].Age <= maxAge)
		{
			result.indices[index++] = i;
		}
	}
	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}

// Function for linear search based on selected transport mode (Sorted Array)
AttributeResult sortedLinearSearchByMode(Resident *array, int size, string mode)
{
	// Declare result object
	AttributeResult result;

	// Start timer
	auto start = high_resolution_clock::now();

	// Get final count for storage size
	int finalCount = 0;
	for (int i = 0; i < size; i++)
	{
		// If the current value exceeds the selected transport, end loop
		if (array[i].ModeOfTransport > mode)
		{
			break;
		}

		// Increment number of comparisons performed
		result.comparisons++;

		// Increment final count if the selected mode matches current value
		if (array[i].ModeOfTransport == mode)
		{
			finalCount++;
		}
	}

	// If final count is 0, that means there is no record
	if (finalCount == 0)
	{
		// End timer
		auto end = high_resolution_clock::now();

		// Get duration
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

		// Identify bytes used
		result.memoryBytes = sizeof(Resident) * size + sizeof(AttributeResult) + sizeof(finalCount);

		return result; // Return result object
	}

	// store into AttributeResult
	result.count = finalCount;

	// Create container to store result
	result.indices = new int[result.count];

	int index = 0;
	for (int i = 0; i < size; i++)
	{
		if (array[i].ModeOfTransport > mode)
		{
			break;
		}

		if (array[i].ModeOfTransport == mode)
		{
			result.indices[index++] = i;
		}
	}
	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	// Get total memory used
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count + sizeof(AttributeResult) + sizeof(finalCount) + sizeof(index) + sizeof(start) + sizeof(end) + sizeof(result.timeMicroseconds);

	return result;
}

// sort searching algorithm -- binary
AttributeResult binarySearchByAge(Resident *array, int size, int minAge, int maxAge)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	if (minAge > maxAge || size == 0)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	int firstIndex = -1; // define the first index
	int left = 0, right = size - 1;

	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		result.comparisons++;

		if (array[mid].Age >= minAge)
		{
			firstIndex = mid;
			right = mid - 1; //[left,mid-1] -- left
		}
		else
		{
			left = mid + 1; //[mid+1,right] -- right
		}
	}
	// all elements < minAge OR all elements > maxAge
	if (firstIndex == -1 || array[firstIndex].Age > maxAge)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// define the last index
	int lastIndex = -1;
	left = 0;
	right = size - 1;

	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		result.comparisons++;

		if (array[mid].Age <= maxAge)
		{
			lastIndex = mid;
			left = mid + 1;
		}
		else
		{
			right = mid - 1;
		}
	}

	result.count = lastIndex - firstIndex + 1;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	for (int i = 0; i < result.count; i++)
	{
		result.indices[i] = firstIndex + i;
	}

	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}
AttributeResult binarySearchByMode(Resident *array, int size, const string &mode)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	// find the first index
	int left = 0, right = size - 1;
	int firstIndex = -1;

	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		result.comparisons++;

		if (array[mid].ModeOfTransport == mode)
		{
			firstIndex = mid;
			right = mid - 1;
		}
		else if (array[mid].ModeOfTransport < mode)
		{
			left = mid + 1;
		}
		else
		{
			right = mid - 1;
		}
	}
	if (firstIndex == -1)
	{
		auto end = high_resolution_clock::now();
		result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
		result.memoryBytes = sizeof(Resident) * size;
		return result;
	}

	// find final index
	int lastIndex = firstIndex;
	left = firstIndex;
	right = size - 1;
	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		result.comparisons++;

		if (array[mid].ModeOfTransport == mode)
		{
			lastIndex = mid;
			left = mid + 1;
		}
		else
		{
			right = mid - 1;
		}
	}

	result.count = lastIndex - firstIndex + 1;
	result.indices = new int[result.count];
	result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

	for (int i = 0; i < result.count; i++)
	{
		result.indices[i] = firstIndex + i;
	}

	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}
AttributeResult binarySearchByDistance(Resident *array, int size, double threshold, bool greaterThan)
{
	AttributeResult result;

	auto start = high_resolution_clock::now();

	if (greaterThan)
	{
		// The first position greater than the distance
		int firstIndex = findFirstIndexByDistance(array, size, threshold, result.comparisons);

		if (firstIndex == -1)
		{
			auto end = high_resolution_clock::now();
			result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
			result.memoryBytes = sizeof(Resident) * size;
			return result;
		}

		result.count = size - firstIndex;
		result.indices = new int[result.count];
		result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

		for (int i = 0; i < result.count; i++)
		{
			result.indices[i] = firstIndex + i;
		}
	}
	else
	{
		// Less than threshold: Find the last position that is less than the threshold.
		int left = 0, right = size - 1;
		int lastIndex = -1;

		while (left <= right)
		{
			int mid = left + (right - left) / 2;
			result.comparisons++;

			if (array[mid].DailyDistance < threshold)
			{
				lastIndex = mid;
				left = mid + 1;
			}
			else
			{
				right = mid - 1;
			}
		}

		if (lastIndex == -1)
		{
			auto end = high_resolution_clock::now();
			result.timeMicroseconds = duration_cast<microseconds>(end - start).count();
			result.memoryBytes = sizeof(Resident) * size;
			return result;
		}

		result.count = lastIndex + 1;
		result.indices = new int[result.count];
		result.memoryBytes = sizeof(Resident) * size + sizeof(int) * result.count;

		for (int i = 0; i < result.count; i++)
		{
			result.indices[i] = i;
		}
	}

	auto end = high_resolution_clock::now();
	result.timeMicroseconds = duration_cast<microseconds>(end - start).count();

	return result;
}

int findFirstIndexByDistance(Resident array[], int size, double distance, long long &comparisons)
{
	int left = 0, right = size - 1;
	int result = -1;

	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		comparisons++;

		if (array[mid].DailyDistance > distance)
		{
			result = mid;
			right = mid - 1;
		}
		else
		{ // array[mid].DailyDistance <= distance
			left = mid + 1;
		}
	}
	return result;
}

void printSearchResult(const AttributeResult &result, Resident array[], const string &title)
{
	cout << "\n"
		 << title << endl;
	cout << endl;

	if (result.count == 0)
	{
		return;
	}

	cout << "Number    ID     Age    Mode of Transport      Daily of Distance(km)  Carbon Emission Factor    Days Per Month    " << endl;

	int displayCount = (result.count < 10) ? result.count : 10;
	for (int i = 0; i < displayCount; i++)
	{
		int idx = result.indices[i];
		cout << " " << setw(3) << (i + 1)
			 << setw(9) << array[idx].Id
			 << setw(7) << array[idx].Age
			 << setw(15) << array[idx].ModeOfTransport
			 << setw(25) << fixed << setprecision(2) << array[idx].DailyDistance
			 << setw(24) << fixed << setprecision(4) << array[idx].CarbonEmissionFactor
			 << setw(20) << array[idx].AverageDayPerMonth << endl;
	}

	if (result.count > 10)
	{
		cout << (result.count - 10) << " Record not displayed" << endl;
	}
}
