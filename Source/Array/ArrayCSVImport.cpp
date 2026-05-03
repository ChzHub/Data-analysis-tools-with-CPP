#include "../../Header/Resident.hpp"

Resident *importCSV(string filename, int &fileSize)
{
	ifstream file(filename);
	if (!file.is_open())
	{
		cout << "Can't open file: " << filename << endl;
		fileSize = 0;
		return nullptr;
	}

	string line;
	getline(file, line); // skip the header

	int capacity = 10;
	int size = 0;
	Resident *array = new Resident[capacity];

	while (getline(file, line))
	{
		if (line.empty())
		{
			continue; // skip the empty line
		}

		// need to scale up
		if (size >= capacity)
		{
			capacity *= 2;
			Resident *newArray = new Resident[capacity];

			// copy the old array
			for (int i = 0; i < size; i++)
			{
				newArray[i] = array[i];
			}

			delete[] array;
			array = newArray;
		}

		istringstream ss(line);
		string id, mode, temp;
		int age, days;
		double distance, factor;

		getline(ss, id, ',');
		getline(ss, temp, ',');
		age = stoi(temp); // translate string(temp) to int(age)
		getline(ss, mode, ',');
		getline(ss, temp, ',');
		distance = stod(temp);
		getline(ss, temp, ',');
		factor = stod(temp);
		getline(ss, temp, ',');
		days = stoi(temp);

		array[size].Id = id;
		array[size].Age = age;
		array[size].ModeOfTransport = mode;
		array[size].DailyDistance = distance;
		array[size].CarbonEmissionFactor = factor;
		array[size].AverageDayPerMonth = days;

		// Can't use because 'school bus' have space
		// replace(line.begin(), line.end(), ',', ' ');  //change the ',' to ' '
		// istringstream stringStream(line);  //create a string stream

		// stringStream >> array[size].id >> array[size].age >> array[size].ModeOfTransport >> array[size].DailyDistance >> array[size].CarbonEmissionFactor >> array[size].AverageDayPerMonth;
		size++;
	}

	file.close();
	fileSize = size;

	return array;
}

Resident *integrateCSVFile(const string files[], int fileCount, int &totalSize)
{
	totalSize = 0;

	for (int i = 0; i < fileCount; i++)
	{
		ifstream file(files[i]);
		if (!file.is_open())
			continue;

		string line, header;
		getline(file, header);

		while (getline(file, line))
		{
			if (!line.empty())
				totalSize++;
		}
		file.close();
	}

	if (totalSize == 0)
		return nullptr;

	Resident *integrateArry = new Resident[totalSize];
	int currentIndex = 0;

	for (int i = 0; i < fileCount; i++)
	{
		int fileSize;
		Resident *fileData = importCSV(files[i], fileSize);

		if (fileData != nullptr)
		{
			for (int j = 0; j < fileSize; j++)
			{
				integrateArry[currentIndex++] = fileData[j];
			}
		}
		delete[] fileData;
	}

	return integrateArry;
}
