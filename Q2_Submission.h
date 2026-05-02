#pragma once
#include <iostream>
using namespace std;

//Hammad Rehan
//i25-0816

//handle edge case for file size 
// what happens if size <0 
//handle null ptr

class File
{

private:

	char* name = nullptr;
	char* content = nullptr;
	int size = 0; //size of file in mbs


	void initializeDynamicArray(int size, char*& ptr);

	int strln(const char* str) const;

	void strCpy(const char* arrayToCopy, char*& NewArr, int size);

	char* concatenate(const char* str1, const char* str2) const;

public:


	//constructors
	File(const char* name, const char* content, int size);

	File(const File& cp);

	//getters
	const char* getName() const;
	const char* getContent() const;
	int getSize() const;

	//operators
	bool operator < (const File& other) const;

	File operator + (const File& other) const;

	//destructor
	~File();


};

void File::initializeDynamicArray(int size, char*& ptr) {
	ptr = new char[size + 1];
	ptr[size] = '\0';
	return;
}

int File::strln(const char* str) const
{
	if (!str) //check null ptr
		return 0;

	int i = 0;
	while (str[i] != '\0') i++;
	return i;
}

void File::strCpy(const char* arrayToCopy, char*& NewArr, int size)
{
	initializeDynamicArray(size, NewArr);

	for (int i = 0; i < size; i++) NewArr[i] = arrayToCopy[i];
	return;

}

char* File::concatenate(const char* str1, const char* str2) const {

	if (!str1 && !str2)// if both are nullptrs
		return nullptr;


	int sizeStr1 = strln(str1);
	int sizeStr2 = strln(str2);

	int size = sizeStr1 + sizeStr2;

	char* concatString = new char[size + 1];

	int i = 0;

	//----copy string 1
	if (str1 != nullptr)
		for (i; i < sizeStr1; i++)
			*(concatString + i) = *(str1 + i);



	//----copy string 2
	int j = 0;
	if (str2 != nullptr)
		for (j; j < sizeStr2; i++, j++)
			*(concatString + i) = *(str2 + j);


	*(concatString + size) = '\0';
	return concatString;
}




File::File(const char* name, const char* content, int size) :size(size) {
	if (size > 0 && name != nullptr && content != nullptr) {

		strCpy(name, this->name, strln(name));
		strCpy(content, this->content, strln(content));
		cout << "File created with name " << name << " of Size " << size << endl;
	}
	else {

		strCpy("Invalid", this->name, strln("Invalid"));
		strCpy("Null", this->content, strln("Null"));
		this->size = 0;
	}

}

File::File(const File& cp) :size(cp.size) {
	if (cp.size > 0 && cp.name != nullptr && cp.content != nullptr) {

		strCpy(cp.name, this->name, strln(cp.name));
		strCpy(cp.content, this->content, strln(cp.content));
		cout << "File created with name " << name << " of Size " << size << endl;
	}
	else {

		strCpy("Invalid", this->name, strln("Invalid"));
		strCpy("Null", this->content, strln("Null"));
		this->size = 0;
	}
}

//getters
const char* File::getName() const { return name; }
const char* File::getContent() const { return content; }
int File::getSize() const { return size; }

//operators
bool File:: operator < (const File& other) const
{
	if (this->size < other.size)
		return true;
	else return false;
}

File File:: operator + (const File& other) const
{
	if (this->size == 0 || other.size == 0)
		return File(nullptr, nullptr, 0);

	int NewSize = this->size + other.size;
	char* NewName = concatenate(name, "_");
	char* temp = NewName;
	NewName = concatenate(NewName, other.name);
	delete[] temp;
	char* NewContent = concatenate(content, other.content);

	File merged(NewName, NewContent, NewSize);
	delete[] NewName;
	delete[] NewContent;
	return merged;

}

//destructor
File::~File() {
	cout << "File deleted with name " << name << " of Size " << size << endl;
	delete[] name;
	delete[] content;
}


//handle edge cases 
//check all ptrs
//remember to make destructors

class Storage
{

private:

	int capacity; // total storage in MB
	int usedSpace; // MB currently occupied
	int fileCount; // number of files currently stored
	int maxFiles; //current size of the files array
	File** files; // dynamic array of File pointers, initial capacity 10


	void DoubleCapacity(File**& files, int& maxFiles);
	int strln(const char* str) const;
	bool areEqual(const char* s1, const char* s2) const;

public:

	Storage(int capacityMB);
	~Storage();
	void displayFiles();
	int getAvailableSpace() const;
	bool saveFile(const File& file);
	File* getFile(const char* name) const;
	bool isFull() const;
	bool deleteFile(const char* name);
};


void Storage::displayFiles()
{
	for (int i = 0; i < fileCount; i++)
	{
		std::cout << ((*(files + i))->getName());
	}
}

Storage::Storage(int capacityMB) {
	if (capacityMB >= 0)
	{
		usedSpace = 0;
		fileCount = 0;
		maxFiles = 10;
		capacity = capacityMB;
		files = new File * [maxFiles];
		cout << "Storage Object created with capacity " << capacity;
	}
	else
	{
		cout << "Invalid Size entered";
		usedSpace = 0;
		fileCount = 0;
		maxFiles = 0;
		capacity = 0;
		files = nullptr;

	}

}

void Storage::DoubleCapacity(File**& files, int& maxFiles) {
	int currentSize = maxFiles;
	maxFiles *= 2; //double size

	//copy to new arr
	File** newfiles = new File * [maxFiles];
	for (int i = 0; i < currentSize; i++)
		newfiles[i] = files[i];
	//cleanup
	delete[] files;
	files = newfiles;
	newfiles = nullptr;
}

int Storage::getAvailableSpace() const
{
	return capacity - usedSpace;
}

bool Storage::saveFile(const File& file) {

	if (file.getSize() <= 0 || file.getSize() > getAvailableSpace())
		return false;

	if (fileCount + 1 >= maxFiles)
		DoubleCapacity(files, maxFiles);



	usedSpace += file.getSize();//add to used space
	files[fileCount] = new File(file);//store file
	fileCount++;//add to fileCount
	return true;

}

int Storage::strln(const char* str) const
{
	if (!str) //check null ptr
		return 0;

	int i = 0;
	while (str[i] != '\0') i++;
	return i;
}

bool Storage::areEqual(const char* s1, const char* s2) const {


	if (!s1 || !s2) //check for nullptrs
		return false;

	int size1 = strln(s1);
	int size2 = strln(s2);
	if (size1 != size2)
		return false;
	else
		for (int i = 0; i < size1; i++)
			if (*(s1 + i) != *(s2 + i))
				return false;


	return true;

}

File* Storage::getFile(const char* name) const {

	bool matchFound = false;
	int i = 0;
	for (i = 0; i < fileCount && matchFound == false; i++) {
		matchFound = areEqual((files[i]->getName()), name);
	}

	if (matchFound == false) return nullptr;
	else return files[i - 1];
}


bool Storage::isFull() const {
	if (!getAvailableSpace()) return true;
	return false;
}

Storage::~Storage() {
	if (files != nullptr) {
		for (int i = 0; i < fileCount; i++)
			if (files[i] != nullptr) delete files[i];
		delete[] files;
	}
}

bool Storage::deleteFile(const char* name) {

	if (!name) return false; //null check

	bool matchFound = false;
	int i = 0;
	for (i = 0; i < fileCount && matchFound == false; i++) {
		matchFound = areEqual((files[i]->getName()), name);
	}

	if (matchFound == false) return false;


	i -= 1;
	usedSpace -= files[i]->getSize();//free space
	delete files[i]; //delete the found file

	for (i; i < fileCount - 1; i++)
	{
		files[i] = files[i + 1];
	}

	fileCount--;
	files[i] = nullptr;
	return true;
	//Removes the file with the given name, frees its space, and shifts the array.Returns false if not found.
}

class RAM {
private:

	int capacity; // total RAM in MB
	int usedMemory; // MB currently allocated

public:
	RAM(int capacityMB);
	~RAM();
	bool allocate(int sizeMB);
	void deallocate(int sizeMB);
	int getAvailableMemory() const;
	int getUsedMemory()const { return usedMemory; }
	int getCapacity() const { return capacity; }


};


RAM::~RAM()
{
	cout << "RAM Obeject deleted ";
}

RAM::RAM(int capacityMB)
{
	if (capacityMB > 0) {
		cout << "RAM Object created ";
		capacity = capacityMB;
		usedMemory = 0;
	}
	else { cout << "Invalid Input for RAM object "; capacity = usedMemory = 0; }
}

int RAM::getAvailableMemory() const {
	return (capacity - usedMemory);
}


void RAM::deallocate(int sizeMB) {

	if (sizeMB < 0) return;

	if (usedMemory - sizeMB < 0) usedMemory = 0;
	else usedMemory -= sizeMB;
}

bool RAM::allocate(int sizeMB) {

	if (sizeMB <= getAvailableMemory() && sizeMB > -1) {
		usedMemory += sizeMB;
		return true;
	}
	else return false;

}

class RecycleBin {
private:
	File** deletedFiles = nullptr; // dynamic array, starts at capacity 5
	int fileCount = 0;
	int maxFiles = 5;
	Storage* storage;
	char* name = nullptr; // = "RecycleBin"
	int diskSize = 10; // = 10
	int ramRequired = 30; // = 30
public:
	bool isRunning = false;

public:

	int getRam() {
		return ramRequired;
	}

	bool getRunning() { return isRunning; }
	bool getDisk() { return diskSize; }

	RecycleBin(Storage* storage)
	{
		this->storage = storage;
		deletedFiles = new File * [5];
		fileCount = 0;
		maxFiles = 5;
		name = (char*)"RecycleBin"; //read only
		diskSize = 10;
		ramRequired = 30;
		isRunning = false;

	}

	~RecycleBin()
	{
		if (deletedFiles != nullptr)
		{
			for (int i = 0; i < fileCount; i++)
			{
				if (deletedFiles[i] != nullptr) delete deletedFiles[i];
			}
			delete[] deletedFiles;
		}
	}

	void DoubleCapacity()
	{
		int currentSize = maxFiles;
		maxFiles *= 2; //double size

		//copy to new arr
		File** newfiles = new File * [maxFiles];
		for (int i = 0; i < currentSize; i++)
			newfiles[i] = deletedFiles[i];
		//cleanup
		delete[] deletedFiles;
		deletedFiles = newfiles;
		newfiles = nullptr;

	}

	void addFile(const File& file) {

		if (!isRunning)
		{
			cout << "ERROR!!! recycle bin is not running... " << endl; \
				return;
		}

		if (fileCount >= maxFiles) DoubleCapacity();

		deletedFiles[fileCount++] = new File(file);

	}

	int strln(const char* str) const
	{
		if (!str) //check null ptr
			return 0;

		int i = 0;
		while (str[i] != '\0') i++;
		return i;
	}

	bool areEqual(const char* s1, const char* s2) const {


		if (!s1 || !s2) //check for nullptrs
			return false;

		int size1 = strln(s1);
		int size2 = strln(s2);
		if (size1 != size2)
			return false;
		else
			for (int i = 0; i < size1; i++)
				if (*(s1 + i) != *(s2 + i))
					return false;


		return true;

	}

	bool restoreFile(const char* filename) {

		if (filename == nullptr || !isRunning)	return false;

		bool matchFound = false;
		int i;
		for (i = 0; i < fileCount && !matchFound; i++)
		{
			matchFound = areEqual(deletedFiles[i]->getName(), filename);
		}

		if (!matchFound) return false;


		i--;
		if (!storage->saveFile(*deletedFiles[i])) return false;
		delete deletedFiles[i];

		for (i; i < fileCount - 1; i++)
		{
			deletedFiles[i] = deletedFiles[i + 1];
		}

		fileCount--;
		deletedFiles[i] = nullptr;
		return true;

	}

	void emptyBin() {


		if (!isRunning) return;

		for (int i = 0; i < fileCount; i++)
		{

			if (storage->getFile((deletedFiles[i]->getName())))
			{
				storage->deleteFile(deletedFiles[i]->getName()); //delte files from storage
			}
		}

		//clear the bin
		for (int i = 0; i < fileCount; i++)
		{
			delete deletedFiles[i];
			deletedFiles[i] = nullptr;

		}

		/*delete[] deletedFiles;
		deletedFiles = nullptr;*/
		fileCount = 0;
	}

	void listBin() const {

		for (int i = 0; i < fileCount; i++) {

			cout << deletedFiles[i]->getName() << endl;

		}

	}

	int getFileCount() const { return fileCount; }

	void operator-(const char* filename) {

		if (!isRunning || !filename) return;

		int i = 0;
		bool matchFound = false;

		for (i = 0; i < fileCount && !matchFound; i++)
			matchFound = areEqual(deletedFiles[i]->getName(), filename);

		if (!matchFound) return;

		i--;
		storage->deleteFile(deletedFiles[i]->getName());
		delete deletedFiles[i];

		for (i; i < fileCount - 1; i++)
			deletedFiles[i] = deletedFiles[i + 1];

		deletedFiles[fileCount - 1] = nullptr;

		fileCount--;
	}

	void SetRunning(bool value)
	{
		isRunning = value;
	}

};


class FileExplorer {
private:
	Storage* storage;
	char* name; // = "FileExplorer"
	int diskSize; // = 20
	int ramRequired; // = 50
public:
	bool isRunning;

public:

	int getRam() {
		return ramRequired;
	}

	FileExplorer(Storage* storage) {

		this->storage = storage;
		name = (char*)"FileExplorer";
		diskSize = 20;
		ramRequired = 50;
		isRunning = false;

	}

	~FileExplorer()
	{

	}

	bool getRunning() { return isRunning; }
	bool getDisk() { return diskSize; }
	void SetRunning(bool value)
	{
		isRunning = value;
	}

	bool createFile(const char* name, const char* content, int size) {
		if (!isRunning || !name || !content || storage->getAvailableSpace() < size) return false;

		File myFile(name, content, size);

		return storage->saveFile(myFile);


	}

	void listFiles() const {
		if (!isRunning) return;

		storage->displayFiles();
	}

	File* viewFile(const char* name) const {
		if (!isRunning || !name) return nullptr;

		return storage->getFile(name);
	}

	bool deleteFile(const char* name, RecycleBin* bin) {


		if (!isRunning || !name) return false;
		if (bin != nullptr && !bin->getRunning()) return false;

		File* found = storage->getFile(name);  
		if (!found) return false;

		if (bin != nullptr) bin->addFile(*(storage->getFile(name)));

		return storage->deleteFile(name);


	}
};

//add function to append result to history
//not complete fucking finish this plz


class Calculator
{
private:
	char** history; // dynamic array of calculation strings
	int historyCount, maxHistory;
	double variables[26]; // A maps to index 0, Z to index 25
	double* memory; // dynamic array of stored results
	int memoryCount, maxMemory;
	char* name; // = "Calculator"
	int diskSize; // = 15
	int ramRequired; // = 40
public:
	bool isRunning;


public:

	int getLength(const char* str) {

		if (!str)
			return 0;


		int i = 0;

		while (*(str + i) != '\0') {
			i++;
		}

		return i;

	}


	char* intToStr(int num, char* ptr) const
	{

		int temp = num;
		int i = 0;


		char* str1 = new char(0);
		bool isNegative = false;

		if (num == 0) return str1;
		delete str1;

		while (temp != 0)
		{
			i++;
			temp /= 10;
		}

		if (num < 0) { isNegative = true; i++; }

		char* str = new char[i + 1];
		temp = i;
		i--;
		while (num != 0 && i > -1)
		{
			*(str + i) = num % 10 + '0';
			num /= 10;
			i--;
		}

		if (isNegative) str[0] = '-';


		str[temp] = '\0';
		ptr = str;
		return str;
	}

	char* concatenate(const char* str1, const char* str2) {

		if (!str1 && !str2)// if both are nullptrs
			return nullptr;


		int sizeStr1 = getLength(str1);
		int sizeStr2 = getLength(str2);

		int size = sizeStr1 + sizeStr2;

		char* concatString = new char[size + 1];

		int i = 0;

		//----copy string 1
		for (i; i < sizeStr1; i++)
			*(concatString + i) = *(str1 + i);



		//----copy string 2
		int j = 0;
		for (j; j < sizeStr2; i++, j++)
			*(concatString + i) = *(str2 + j);


		*(concatString + size) = '\0';
		return concatString;
	}

	void doubleHistory() {
		maxHistory *= 2;
		char** newHistory = new char* [maxHistory];
		for (int i = 0; i < historyCount; i++)
			newHistory[i] = history[i];
		delete[] history;
		history = newHistory;
		return;
	}

	void addToHistory(double num1, double num2, char op, double result) {

		if (historyCount >= maxHistory) doubleHistory();


		char* strNum1 = intToStr((int)num1, nullptr);
		char* strNum2 = intToStr((int)num2, nullptr);
		char* strRes = intToStr((int)result, nullptr);
		char op1[2] = { op,'\0' };


		char* temp = strNum1;
		strNum1 = concatenate(strNum1, " ");
		delete[] temp;
		temp = strNum1;
		strNum1 = concatenate(strNum1, (char*)op1);
		delete[] temp;
		temp = strNum1;
		strNum1 = concatenate(strNum1, strNum2);
		delete[] temp;
		temp = strNum1;
		strNum1 = concatenate(strNum1, " = ");
		delete[] temp;
		temp = strNum1;
		strNum1 = concatenate(strNum1, strRes);
		delete temp;

		delete[] strNum2;
		delete[] strRes;

		history[historyCount++] = strNum1;

		return;
	}

	bool exportHistory(const char* filename, Storage* storage) {
		if (!isRunning || !filename || !storage) return false;

		char* content = new char[1];
		content[0] = '\0';

		for (int i = 0; i < historyCount; i++) {
			char* temp = concatenate(content, history[i]);
			char* temp2 = concatenate(temp, "\n");
			delete[] content;
			delete[] temp;
			content = temp2;
		}

		File Export(filename, content, 1);
		bool result = storage->saveFile(Export);
		delete[] content;
		return result;
	}

	int getRam() {
		return ramRequired;
	}

	bool getRunning() { return isRunning; }
	bool getDisk() { return diskSize; }

	Calculator()
	{
		isRunning = false;

		for (int i = 0; i < 26; i++)
		{
			variables[i] = 0;
		}

		memoryCount = 0;
		maxMemory = 5;
		maxHistory = 5;
		historyCount = 0;

		history = new char* [maxHistory];
		memory = new double[maxMemory];

		ramRequired = 40;
		diskSize = 15;

		name = new char[10];
		name[0] = (char)"C";
		name[1] = (char)"a";
		name[2] = (char)"l";
		name[3] = (char)"C"; //lmao this is so dumb
		name[3] = (char)"C";
		name[4] = (char)"u";
		name[5] = (char)"l";
		name[6] = (char)"t";
		name[7] = (char)"o";
		name[8] = (char)"r";
		name[9] = '\0';


	}

	~Calculator() {


		delete[] name;

		for (int i = 0; i < historyCount; i++)
		{
			delete history[i];
		}
		delete[] history;

		delete[] memory;

	}

	void DoubleMemory() {
		maxMemory *= 2;

		double* newArr = new double[maxMemory];
		for (int i = 0; i < memoryCount; i++)
		{
			newArr[i] = memory[i];
		}

		delete[] memory;
		memory = newArr;
		newArr = nullptr;

		return;
	}

	void StoreInMemory(double result) {
		if (memoryCount >= maxMemory) DoubleMemory();

		memory[memoryCount++] = result;

	}

	double add(double a, double b)
	{
		if (!isRunning) { StoreInMemory(0); return 0.0; }

		double result = a + b;
		StoreInMemory(result);


		//store history
		addToHistory(a, b, '+', result);

		return result;

	}

	double subtract(double a, double b)
	{
		if (!isRunning) { StoreInMemory(0); return 0.0; }

		double result = a - b;
		StoreInMemory(result);

		//store history
		addToHistory(a, b, '-', result);
		return result;

	}

	double multiply(double a, double b)
	{
		if (!isRunning) { StoreInMemory(0); return 0.0; }

		double result = a * b;
		StoreInMemory(result);

		//store history
		addToHistory(a, b, '*', result);

		return result;

	}

	double divide(double a, double b) {

		if (!isRunning) { StoreInMemory(0); return 0.0; }

		if (b == 0)
		{
			cout << "Invalid!!! can not divide by zero" << endl;
			return 0.0;
		}

		double result = a / b;
		StoreInMemory(result);
		addToHistory(a, b, '/', result);
		//store history

		return result;
	}

	double power(double base, double exp)
	{
		if (!isRunning) { StoreInMemory(0); return 0.0; }

		double result = 1;

		for (int i = 0; i < exp; i++)
			result *= base;

		StoreInMemory(result);

		//store history

		return result;
	}

	double squareRoot(double value) {
		if (value < 0.0)
		{
			StoreInMemory(0);
			cout << "Invalid value Entered" << endl;
			return 0.0;
		}

		for (double i = 0; i < value; i += 0.1)
		{
			if ((i * i) == value) {
				StoreInMemory(i);
				return i;
			}
		}

		StoreInMemory(0);
		return 0.0;

	}

	void storeVariable(char name, double value) {

		if (!isRunning) return;

		int index = -1;

		if (name >= 65 && name <= 90)
			index = name - 65;
		else if (name >= 97 && name <= 122)
			index = name - 97;

		if (index != -1)
			variables[index] = value;

	}



	double recallVariable(char name) const {

		if (!isRunning) return 0.0;

		int index = -1;

		if (name >= 65 && name <= 90)
			index = name - 65;
		else if (name >= 97 && name <= 122)
			index = name - 97;

		if (index != -1)
			return variables[index];

		else return 0.0;

	}

	double getSum() const {
		if (!isRunning || memoryCount == 0) return 0.0;

		int sum = 0;
		for (int i = 0; i < memoryCount; i++)
		{
			sum += memory[i];
		}
		return sum;
	}

	double getMin() const {
		if (!isRunning || memoryCount == 0) return 0.0;

		int min = memory[0];
		for (int i = 0; i < memoryCount; i++)
		{
			if (memory[i] < min)
				min = memory[i];
		}

		return min;

	}

	double getMax() const {
		if (!isRunning || memoryCount == 0) return 0.0;

		int max = memory[0];
		for (int i = 0; i < memoryCount; i++)
		{
			if (memory[i] > max)
				max = memory[i];
		}

		return max;

	}

	double getMean() const
	{
		if (!isRunning || memoryCount == 0) return 0.0;

		double sum = getSum();
		sum /= memoryCount;
		return sum;
	}

	int getMemoryCount() const {
		return memoryCount;
	}

	double operator()(double a, char op, double b) {

		switch (op)
		{
		case '+':
			return add(a, b);
			break;
		case '-':
			return subtract(a, b);
			break;
		case '*':
			return multiply(a, b);
			break;
		case '/':
			return divide(a, b);
			break;
		default:
			cout << "invalid Input ";
			break;
		}

		return 0.0;
	}

	double operator[](char varName) const
	{
		return recallVariable(varName);
	}



	void SetRunning(bool value)
	{
		isRunning = value;
	}
};

class Settings {

private:

	char** keys; // dynamic array of setting keys
	char** values; // parallel array of setting values
	int count, maxPairs;
	char* name; // = "Settings"
	int diskSize; // = 5
	int ramRequired; // = 20
public:
	bool isRunning;

public:

	int getRam() {
		return ramRequired;
	}

	bool getRunning() { return isRunning; }
	bool getDisk() { return diskSize; }

	Settings() {

		count = 5;
		maxPairs = 5;
		isRunning = false;
		ramRequired = 20;

		keys = new char* [5];
		values = new char* [5];


		keys[0] = (char*)"font_size";
		keys[1] = (char*)"font_family";
		keys[2] = (char*)"theme";
		keys[3] = (char*)"language";
		keys[4] = (char*)"date_format";

		values[0] = (char*)"12";
		values[1] = (char*)"Arial";
		values[2] = (char*)"light";
		values[3] = (char*)"English";
		values[4] = (char*)"DD/MM/YYYY";
	}

	~Settings() {



		delete[] values;
		delete[] keys;
		values = nullptr;
		keys = nullptr;

	}


	bool resetToDefault() {

		if (!isRunning) return false;

		values[0] = (char*)"12";
		values[1] = (char*)"Arial";
		values[2] = (char*)"light";
		values[3] = (char*)"English";
		values[4] = (char*)"DD/MM/YYYY";

		return true;
	}

	int strln(const char* str) const
	{
		if (!str) //check null ptr
			return 0;

		int i = 0;
		while (str[i] != '\0') i++;
		return i;
	}


	bool areEqual(const char* s1, const char* s2) const {


		if (!s1 || !s2) //check for nullptrs
			return false;

		int size1 = strln(s1);
		int size2 = strln(s2);
		if (size1 != size2)
			return false;
		else
			for (int i = 0; i < size1; i++)
				if (*(s1 + i) != *(s2 + i))
					return false;


		return true;

	}

	bool setSetting(const char* key, const char* value) {

		if (!isRunning || !key || !value) return false;

		for (int i = 0; i < count; i++) {
			if (areEqual(keys[i], key)) {
				values[i] = (char*)value;
				return true;
			}
		}

		return false;
	}

	const char* getSetting(const char* key) const {

		if (!isRunning || !key) return nullptr;

		for (int i = 0; i < count; i++)
		{
			if (areEqual(keys[i], key))
			{
				return values[i];
			}
		}

		return nullptr;
	}

	void displaySettings() const
	{
		if (!isRunning) return;

		for (int i = 0; i < count; i++)
		{

			cout << keys[i] << " " << values[i];


		}

		return;
	}

	void SetRunning(bool value)
	{
		isRunning = value;
	}

};



class ApplicationManager {
private:
	FileExplorer* fileExplorer;
	RecycleBin* recycleBin;
	Calculator* calculator;
	Settings* settings;
	Storage* storage;
	RAM* ram;

public:
	~ApplicationManager() {

		delete calculator;
		delete settings;
		delete recycleBin;
		delete fileExplorer;
	}

	ApplicationManager(Storage* storage, RAM* ram)
	{
		this->ram = ram;
		this->storage = storage;
		calculator = new Calculator;
		settings = new Settings;
		recycleBin = new RecycleBin(storage);
		fileExplorer = new FileExplorer(storage);

		File fileExp("FileExplorer", "", 20);
		File recycle("RecycleBin", "", 10);
		File calc("Calculator", "", 15);
		File settingsFile("Settings", "", 5);

		storage->saveFile(fileExp);
		storage->saveFile(recycle);
		storage->saveFile(calc);
		storage->saveFile(settingsFile);
	}

	int strln(const char* str) const
	{
		if (!str) //check null ptr
			return 0;

		int i = 0;
		while (str[i] != '\0') i++;
		return i;
	}

	bool areEqual(const char* s1, const char* s2) const {


		if (!s1 || !s2) //check for nullptrs
			return false;

		int size1 = strln(s1);
		int size2 = strln(s2);
		if (size1 != size2)
			return false;
		else
			for (int i = 0; i < size1; i++)
				if (*(s1 + i) != *(s2 + i))
					return false;


		return true;

	}

	bool launchApp(const char* appName) {

		if (!appName) return false;

		if (areEqual(appName, "FileExplorer"))
		{
			if (!(ram->allocate(fileExplorer->getRam()))) return false;
			fileExplorer->SetRunning(true);
			return true;
		}
		else
			if (areEqual(appName, "Settings"))
			{
				if (!(ram->allocate(settings->getRam()))) return false;
				settings->SetRunning(true);
				return true;
			}
			else
				if (areEqual(appName, "Calculator"))
				{
					if (!(ram->allocate(calculator->getRam()))) return false;
					calculator->SetRunning(true);
					return true;
				}
				else
					if (areEqual(appName, "RecycleBin"))
					{
						if (!(ram->allocate(recycleBin->getRam()))) return false;
						recycleBin->SetRunning(true);
						return true;
					}

					else return false;

	}

	bool closeApp(const char* appName) {
		if (!appName) return false;

		if (areEqual(appName, "FileExplorer"))
		{
			if (!fileExplorer->getRunning())return false;

			ram->deallocate(fileExplorer->getRam());
			fileExplorer->SetRunning(false);
			return true;
		}
		else
			if (areEqual(appName, "Settings"))
			{
				if (!settings->getRunning())return false;
				ram->deallocate(settings->getRam());
				settings->SetRunning(false);
				return true;
			}
			else
				if (areEqual(appName, "Calculator"))
				{
					if (!calculator->getRunning())return false;
					ram->deallocate(calculator->getRam());
					calculator->SetRunning(false);
					return true;
				}
				else
					if (areEqual(appName, "RecycleBin"))
					{
						if (!recycleBin->getRunning())return false;
						ram->deallocate(recycleBin->getRam());
						recycleBin->SetRunning(false);

						return true;
					}

					else return false;
	}

	bool isRunning(const char* appName) const {
		if (!appName) return false;

		if (areEqual(appName, "FileExplorer"))
		{
			if (!fileExplorer->getRunning())return false;
			return true;
		}
		else
			if (areEqual(appName, "Settings"))
			{
				if (!settings->getRunning())return false;
				return true;
			}
			else
				if (areEqual(appName, "Calculator"))
				{
					if (!calculator->getRunning())return false;
					return true;
				}
				else
					if (areEqual(appName, "RecycleBin"))
					{
						if (!recycleBin->getRunning())return false;
						return true;
					}
					else return false;
	}

	void* getApp(const char* appName) const {
		if (!appName) return nullptr;

		if (areEqual(appName, "FileExplorer"))
		{
			return fileExplorer;
		}
		else
			if (areEqual(appName, "Settings"))
			{

				return settings;
			}
			else
				if (areEqual(appName, "Calculator"))
				{

					return calculator;
				}
				else
					if (areEqual(appName, "RecycleBin"))
					{

						return recycleBin;
					}
					else return nullptr;
	}

	void displayAll() const
	{


		cout << "fileExplorer " << fileExplorer->getRunning()
			<< " Size is " << fileExplorer->getDisk()
			<< " ram used is " << fileExplorer->getRam();

		cout << "settings " << settings->getRunning()
			<< " Size is " << settings->getDisk()
			<< " ram used is " << settings->getRam();

		cout << "calculator " << calculator->getRunning()
			<< " Size is " << calculator->getDisk()
			<< " ram used is " << calculator->getRam();

		cout << "recycleBin " << recycleBin->getRunning()
			<< " Size is " << recycleBin->getDisk()
			<< " ram used is " << recycleBin->getRam();

		return;
	}
};


class Computer {
private:
	Storage* storage;
	RAM* ram;
	ApplicationManager* apps;

public:
	Computer(int storageMB, int ramMB)
	{
		this->storage = new Storage(storageMB);
		this->ram = new RAM(ramMB);
		apps = new ApplicationManager(storage, ram);
	}

	~Computer()
	{
		delete storage;
		delete ram;
		delete apps;

	}

	bool launchApp(const char* appName) {
		return apps->launchApp(appName);
	}

	bool closeApp(const char* appName) {
		return apps->closeApp(appName);
	}


	void displaySystemStatus() const {
		cout << ram->getUsedMemory() << "\n" << apps->isRunning("FileExplorer") << "\n"
			<< apps->isRunning("Calculator") << apps->isRunning("Settings")
			<< "\n" << apps->isRunning("FileExplorer") << apps->isRunning("RecycleBin");
		return;
	}

	bool createFile(const char* name, const char* content, int size) {

		return ((FileExplorer*)(apps->getApp("FileExplorer")))->createFile(name, content, size);
	}

	bool deleteFile(const char* name) {
		return ((FileExplorer*)(apps->getApp("FileExplorer")))->deleteFile(name, (RecycleBin*)apps->getApp("RecycleBin"));
	}

	bool restoreFile(const char* name)
	{
		return ((RecycleBin*)(apps->getApp("RecycleBin")))->restoreFile(name);
	}

	void emptyRecycleBin() {
		((RecycleBin*)(apps->getApp("RecycleBin")))->emptyBin();
	}

	void listFiles() const
	{
		((FileExplorer*)(apps->getApp("FileExplorer")))->listFiles();
	}

	void listRecycleBin() const
	{
		((RecycleBin*)(apps->getApp("RecycleBin")))->listBin();
	}


	//calculator 

	double calculate(double a, char op, double b)
	{
		return (*(Calculator*)(apps->getApp("Calculator")))(a, op, b);
	}

	bool exportCalculations(const char* filename) {
		Calculator* calc = (Calculator*)apps->getApp("Calculator");
		if (!calc || !calc->isRunning) return false;
		if(!((FileExplorer*)apps->getApp("FileExplorer"))->isRunning) return false;
		return calc->exportHistory(filename, storage);
	}


	//settings

	bool setSetting(const char* key, const char* value)
	{
		return ((Settings*)(apps->getApp("Settings")))->setSetting(key, value);
	}

	const char* getSetting(const char* key) const
	{
		return ((Settings*)(apps->getApp("Settings")))->getSetting(key);
	}

	FileExplorer* getFileExplorer() {
		return (FileExplorer*)(apps->getApp("FileExplorer"));
	}
	RecycleBin* getRecycleBin() {
		return (RecycleBin*)(apps->getApp("RecycleBin"));
	}

	Calculator* getCalculator() {
		return (Calculator*)(apps->getApp("Calculator"));
	}

	Settings* getSettings() {
		return (Settings*)(apps->getApp("Settings"));
	}

	Computer& operator+=(const char* appName) {
		launchApp(appName);
		return *this;
	}

	Computer& operator-=(const char* appName)
	{
		closeApp(appName);
		return *this;
	}

	bool operator>(const Computer& other) const {
		return this->ram->getAvailableMemory() > other.ram->getAvailableMemory();
	}

	friend ostream& operator<<(ostream& os, const Computer& comp)
	{
		comp.displaySystemStatus();
		return os;
	}
};
