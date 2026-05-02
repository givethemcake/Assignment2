#pragma once
#pragma once
#include<Windows.h>



int strToInt(const wchar_t* str);
void ClearBuffer(wchar_t* str, int size);
int getLength(const wchar_t* str);
void copyString(const wchar_t* str, wchar_t* Buffer, int size);
wchar_t* intToStr(int num);
bool areEqual(const wchar_t* s1, const wchar_t* s2);
int findSubstring(const wchar_t* str, wchar_t* substring);
void ResizeArr(int*& arr, int& size);
void paint(HDC& hdc, PAINTSTRUCT& ps, HWND& hWnd, wchar_t* Inputbuffer, int InputSize);
void SetUpPage(HDC& hdc);
//void Searchfunc(HDC& hdc, wchar_t*& Inputbuffer, int& InputSize, Col* Coll, int i, int k, int j, wchar_t* renderBuffer, int& renderSize, int& x, int& y, int& bufferIndex);
void AutoSave();
void ParseInput(WPARAM wParam, wchar_t* Inputbuffer, const int& InputSize, wchar_t* WordBuffer, int& WordLen, const int& WordBufferSize);
void buildTabeOfContents(HDC& hdc, HWND& hWnd);


struct Line {
	wchar_t* chars;
	int length;//index of current char
	int currentAlignment; //0 left 1 center 2 right

	Line();
	bool insertChar(wchar_t ch);
	~Line();
};

struct Col {

	Line* lines;
	int linesFilled; //index of current line
	Col();
	bool insertChar(wchar_t ch);
	~Col();
};


struct Page
{
	static int cols;
	static int lines;
	static int charsPerLine;
	static bool SetUpDone;
	static int CurrentSetUpVar;
	wchar_t* TableOfContents;
	bool searching;
	Col* colsPtr;
	int currentCol;

	//constructors

	Page();
	//Page(const Page& other);
	~Page();
	bool insertChar(wchar_t ch);
	int getColCount();
	Col* getColPtr();
	void initializeCols();
	void BuildTable();
	//Page(int cols, int lines);
	//Page(int cols, int lines, int ch); 

};


class Document {
private:
    int currentPage;
    int pageCount;
    Page** Pages;



public:

    static Document* doc;//gonna have to change this maybe make it point to current doc 
    static int CurrentAlignment;// 0 left 1 center 2 right
    static int DocumentCount;
    static int maxDocs;
    static int currentDoc;

    int getPageCount();
    Page* getPagePtr(int index);
    Document(int PageCount = 1);
    bool insertChar(wchar_t ch);
    void FlushWord(wchar_t* WordBuffer, int WordLen);
    int getCurrentPage();
    void addPage();
    void newLine();
    static void BackSpace();
    ~Document();
};

Page::Page()
{
	colsPtr = nullptr;
	this->currentCol = 0;
	TableOfContents = nullptr;

	initializeCols();
}

//Page::Page(const Page& other)
//{ 
//	this->colsPtr=new Col[Page]
//}

Page::~Page() {
	if (colsPtr != nullptr) delete[] colsPtr;
	if (!this->TableOfContents) delete[] TableOfContents;
}

void Page::initializeCols()
{
	this->colsPtr = new Col[Page::cols];
	Page::searching = false;

}

Col::Col()
{
	this->lines = new Line[Page::lines];
	this->linesFilled = 0;
}

Col::~Col() {
	if (lines != nullptr) delete[] lines;
}

Line::Line()
{
	this->currentAlignment = Document::CurrentAlignment;
	this->chars = new wchar_t[Page::charsPerLine + 1];
	for (int i = 0; i < Page::charsPerLine; i++)
		chars[i] = '\0';
	this->length = 0;
}

Line::~Line()
{
	if (chars) delete[] chars;
}

bool Line::insertChar(wchar_t ch) {
	if (this->length == Page::charsPerLine) return false;
	else
	{
		this->chars[length++] = ch;
		this->chars[length] = L'\0';
	}
	return true;
}

bool Col::insertChar(wchar_t ch) {

	while (!lines[this->linesFilled].insertChar(ch))
	{
		//if line insert fails
		if (this->linesFilled == Page::lines - 1) return false;
		else linesFilled++;

	}
	return true;
}

int Page::getColCount() { return Page::cols; }
Col* Page::getColPtr() { return colsPtr; }


bool Page::insertChar(wchar_t ch) {

	while (!colsPtr[this->currentCol].insertChar(ch))
	{
		//if col insert fails
		if (this->currentCol == Page::cols - 1) return false;
		else currentCol++;

	}
	return true;
}

void CountWords(wchar_t* buffer, int& wordCount)
{
	int i = 0;
	bool inWord = false;
	wchar_t delim = L' ';

	while (buffer[i] != L'\0')
	{

		if (buffer[i] != delim)
		{
			if (!inWord)
			{
				wordCount++;
				inWord = true;
			}//do nothing if we were already inside a word
		}
		else // if space found
		{
			inWord = false;
		}

		i++;
	}
}

bool isTerminal(wchar_t* buffer)
{
	wchar_t delim = '.';
	int i = 0;
	int spaces = 0;
	while (buffer[i] != L'\0')
	{
		if (buffer[i] == delim || buffer[i] == L'!' || buffer[i] == L'?')
		{
			wchar_t nextChar = buffer[i + 1];

			if (nextChar == L' ' || nextChar == L'\0')
				spaces++;
		}
		i++;
	}

	if (spaces > 0) return true; //found terminal 
	else return false;

}

bool hasComma(wchar_t* buffer) {
	int i = 0;
	while (buffer[i] != L'\0')
	{
		if (buffer[i++] == ',') return true;
	}
	return false;
}

bool isCapitalized(wchar_t* buffer) {

	int totalWords = 0;
	int capitals = 0;
	bool inWord = false;
	int i = 0;

	while (buffer[i] != L'\0') {
		if (buffer[i] != L' ') {

			if (!inWord) {
				totalWords++;
				if (buffer[i] >= 65 && buffer[i] <= 90)
					capitals++;

				inWord = true;
			}
		}
		else {
			inWord = false;
		}
		i++;
	}

	//this is so fucked

	return (capitals * 2 > totalWords) ? true : false;
}



int extractWords(wchar_t* buffer, int& stringlen)
{
	//int totalWords = 0;
	//int capitals = 0;
	//bool inWord = false;
	int i = 0;
	int startIndex = -1;
	int len = 0;
	bool inWord = false;

	while (buffer[i] != L'\0') {

		if (buffer[i] != L' ')
		{
			if (!inWord)
			{
				startIndex = i;
				inWord = true;
			}
			len++;
		}
		else
		{
			stringlen = len;
			return startIndex;
		}

		i++;
	}
}

//wchar_t* operator+(const wchar_t* str1, const wchar_t* str2)
//{
//	return concatenate(str1, str2);
//}

bool caseComp(wchar_t* s1, const wchar_t* s2)
{
	if (!s1 || !s2) //check for nullptrs
		return false;

	int i = 0;
	while (s1[i] != '\0')
	{
		if (s1[i] >= 65 && s1[i] <= 90) s1[i] += 32;
		i++;
	}

	i = 0;
	/*while (s2[i] != '\0')
	{
		if (s2[i] > 65 && s2[i] < 90) s2[i] += 32;
	}*/

	int size1 = getLength((const wchar_t*)s1);
	int size2 = getLength((const wchar_t*)s2);
	if (size1 != size2)
		return false;
	else
		for (int i = 0; i < size1; i++)
			if (*(s1 + i) != *(s2 + i))
				return false;


	return true;
}

wchar_t* concatenate(const wchar_t* str1, const wchar_t* str2) {

	if (!str1 && !str2)// if both are nullptrs
		return nullptr;


	int sizeStr1 = getLength(str1);
	int sizeStr2 = getLength(str2);

	int size = sizeStr1 + sizeStr2;

	wchar_t* concatString = new wchar_t[size + 1];

	int i = 0;

	//----copy string 1
	for (i; i < sizeStr1; i++)
		*(concatString + i) = *(str1 + i);



	//----copy string 2
	int j = 0;
	for (j; j < sizeStr2; i++, j++)
		*(concatString + i) = *(str2 + j);


	*(concatString + size) = L'\0';
	return concatString;
}//ahhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhh

void Page::BuildTable()
{
	if (!this->TableOfContents)
		delete[] TableOfContents;

	int bufferSize = Page::charsPerLine;
	wchar_t* buffer = new wchar_t[bufferSize];
	wchar_t** Words = new wchar_t* [4];
	bool isStop = false;
	copyString(this->colsPtr->lines->chars, buffer, bufferSize);
	//mkc iska edgecases ki 
	int points = 0;
	int wordCount = 0;
	int charCount = this->colsPtr->lines->length;
	CountWords(buffer, wordCount);

	if (wordCount < 9) points += 2;
	if (charCount < 60) points++;
	if (!isTerminal(buffer)) points += 2;
	if (!hasComma(buffer))points++;
	if (isCapitalized(buffer)) points += 2;
	if (points >= 5) {
		this->TableOfContents = buffer;
		return;
	}
	else
	{
		//extract the first 4 words 
		int wordCount = 0;
		CountWords(buffer, wordCount);
		int startIndex[4] = { 0 };

		if (wordCount >= 4)
		{
			int offset = 0;
			for (int i = 0; i < 4; i++)
			{
				int length = 0;
				extractWords(buffer + offset, length);
				Words[i] = new wchar_t[length + 1];
				copyString(buffer + offset, Words[i], length);
				Words[i][length] = L'\0';
				offset += length + 1;//+1 for space

			}
		}
		else
		{
			Line* fuck = (this->colsPtr->lines);
			int WordsRecorded = wordCount;
			do {


				int offset = 0;
				for (int i = WordsRecorded - wordCount; i < wordCount; i++)
				{
					int length = 0;
					extractWords(buffer + offset, length);
					Words[i] = new wchar_t[length + 1];
					copyString(buffer + offset, Words[i], length);
					Words[i][length] = L'\0';
					offset += length + 1;//+1 for space

				}
				WordsRecorded += wordCount;
				fuck++;
				copyString(fuck->chars, buffer, bufferSize);
				CountWords(buffer, wordCount);

			} while (WordsRecorded < 4);
		}
	}//fuck my life (else block)

	//build this->TableOfContents

	if (caseComp(Words[3], L"was")) isStop = true;
	else if (caseComp(Words[3], L"is")) isStop = true;
	else if (caseComp(Words[3], L"and")) isStop = true;
	else if (caseComp(Words[3], L"the")) isStop = true;
	int stopCondition = isStop ? 3 : 4;

	int size = 0;
	for (int i = 0; i < stopCondition; i++) size += getLength(Words[i]);

	//TableOfContents = new wchar_t[size-4];//acount for all the null chars;
	for (int i = 0; i < stopCondition; i++)
	{
		if (Words[i][0] >= 97 && Words[i][0] <= 122)
			Words[i][0] -= 32;
	}

	this->TableOfContents = Words[0];
	wchar_t* temp = TableOfContents;
	TableOfContents = concatenate(TableOfContents, L" ");
	delete[] temp;
	for (int i = 1; i < stopCondition; i++)
	{
		wchar_t* temp = TableOfContents;
		TableOfContents = concatenate(TableOfContents, Words[i]);
		delete[] temp; //deletes Words[i] on first run
		temp = TableOfContents;
		TableOfContents = concatenate(TableOfContents, L" ");
		delete[] temp;
	}

	for (int i = 1; i < 4; i++) delete Words[i];
	delete Words;
	delete buffer;

}

//Page::Page(int cols, int lines, int ch){
//	this->cols = cols;
//	this->lines = lines;
//	charsPerLine = ch;
//}
//
//Page::Page(int cols, int lines) {
//	this->cols = cols;
//	this->lines = lines;
//	charsPerLine = 40;
//}
//
//Page::Page(int cols) {
//	this->cols = cols;
//	lines = 20;
//	charsPerLine = 40;
//}




Document::Document(int PageCount) {

	this->currentPage = 0;
	this->pageCount = PageCount;
	this->Pages = new Page * [PageCount];
	for (int i = 0; i < pageCount; i++)
		Pages[i] = new Page;
}

void Document::addPage()
{
	pageCount++;
	Page** newPages = new Page * [pageCount];

	for (int i = 0; i < pageCount - 1; i++) newPages[i] = Pages[i];
	newPages[pageCount - 1] = new Page();
	delete[] Pages;
	Pages = newPages;
	newPages = nullptr;

}

void Document::BackSpace()
{

	Document* CurrentDoc = &Document::doc[Document::currentDoc];
	Page* currentPage = CurrentDoc->getPagePtr(CurrentDoc->getCurrentPage());
	Col* CurrentCol = currentPage->getColPtr() + currentPage->currentCol;
	Line* currenLine = CurrentCol->lines + CurrentCol->linesFilled;



	if (currenLine->length > 0) {
		currenLine->length--;
		currenLine->chars[currenLine->length] = '\0';
	}
	else if (CurrentCol->linesFilled > 0)
	{
		CurrentCol->linesFilled--;
		currenLine = CurrentCol->lines + CurrentCol->linesFilled;
		if (currenLine->length > 0) {
			currenLine->length--;
			currenLine->chars[currenLine->length] = '\0';
		}
	}
	else if (currentPage->currentCol > 0)
	{
		currentPage->currentCol--;
		CurrentCol = currentPage->getColPtr() + currentPage->currentCol;
		if (CurrentCol->linesFilled > 0)
		{
			CurrentCol->linesFilled--;
			currenLine = CurrentCol->lines + CurrentCol->linesFilled;
			if (currenLine->length > 0) {
				currenLine->length--;
				currenLine->chars[currenLine->length] = '\0';
			}
		}
	}

}

bool Document::insertChar(wchar_t ch) {

	while (!Pages[currentPage]->insertChar(ch))
	{
		//if col insert fails
		if (this->currentPage == pageCount - 1) addPage();
		currentPage++;

	}
	return true;
}

int Document::getPageCount() { return pageCount; }
Page* Document::getPagePtr(int index) { return Pages[index]; }


int Document::getCurrentPage() { return currentPage; }

void Document::FlushWord(wchar_t* WordBuffer, int WordLen) {
	if (WordLen == 0) return;

	Page* CurrentPage = Pages[currentPage];
	Col* CurrentCol = &CurrentPage->colsPtr[CurrentPage->currentCol];
	Line* CurrentLine = &CurrentCol->lines[CurrentCol->linesFilled];


	if (CurrentLine->length + WordLen > Page::charsPerLine) //if no more space on current line
	{

		newLine();
	}


	for (int i = 0; i < WordLen; i++)
		insertChar(WordBuffer[i]);
}

void Document::newLine()
{


	Page* CurrentPage = Pages[currentPage];
	Col* CurrentCol = &CurrentPage->colsPtr[CurrentPage->currentCol];
	Line* CurrentLine = &CurrentCol->lines[CurrentCol->linesFilled];



	if (CurrentCol->linesFilled < Page::lines - 1) //if lines on current cols are not max
	{
		CurrentCol->linesFilled++;
	}
	else
	{
		//if col is filled move to next col
		if (CurrentPage->currentCol < Page::cols - 1) //if not at last col
		{
			CurrentPage->currentCol++;
		}
		else
		{
			//if cols filled move to next page
			addPage();
			currentPage++;
		}
	}
	//handle alignment

	Page* NewPage = Pages[currentPage];
	Col* NewCol = NewPage->colsPtr + NewPage->currentCol;
	NewCol->lines[NewCol->linesFilled].currentAlignment = Document::CurrentAlignment;
}

Document::~Document()
{
	for (int i = 0; i < pageCount; i++) delete Pages[i];
	delete[] Pages;
	this->Pages = nullptr;
}


struct SpellCheck
{
    wchar_t** Words;
    long long int WordCount;
    static SpellCheck* dictionary;
    SpellCheck();
    ~SpellCheck();
    bool isWord(wchar_t* target);
    void ReadFileDic();

};


void ignoreChar(char*& buffer, char delim, int& length)
{
    int len = 0;
    while (*buffer != '\0')
    {
        if (*buffer == delim)
        {
            length = len;
            return;
        }
        buffer++;
        len++;
    }
}

void resizeArr(wchar_t**& cantbebothered, long long int& size)
{

    if (size == 0) {
        size++;
        cantbebothered = new wchar_t* [1];
        cantbebothered[0] = new wchar_t[100];
        return;
    }


    size++;
    wchar_t** fml = new wchar_t* [size];

    for (int i = 0; i < size - 1; i++)
    {
        fml[i] = cantbebothered[i];
    }

    fml[size - 1] = new wchar_t[100];
    delete[] cantbebothered;
    cantbebothered = fml;

}

SpellCheck::SpellCheck()
{
    this->Words = nullptr;
    this->WordCount = 0;

}

SpellCheck::~SpellCheck() {

    if (this->Words != nullptr)
    {
        for (int i = 0; i < WordCount; i++) delete[] this->Words[i];
        delete[] this->Words;
    }
}
void SpellCheck::ReadFileDic()
{
    wchar_t FileName[50] = L"OPTED-Dictionary.csv";
    HANDLE Dictionary = CreateFileW(FileName, GENERIC_READ, NULL, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);


    if (!Dictionary)
    {
        CloseHandle(Dictionary);
        return;
    }



    long long int FileSize = GetFileSize(Dictionary, NULL);
    char* readBuffer = new char[FileSize + 1];
    readBuffer[FileSize] = '\0';
    unsigned long int BytesRead;

    if (!ReadFile(Dictionary, readBuffer, FileSize, &BytesRead, nullptr))
    {
        delete[] readBuffer;
        CloseHandle(Dictionary);
        return;

    }


    if (this->Words != nullptr)
    {
        for (int i = 0; i < WordCount; i++) delete[] this->Words[i];
        delete[] this->Words;
    }
    this->WordCount = 0;
    this->Words = new wchar_t* [200000];
    for (int i = 0; i < 200000; i++)
        this->Words[i] = new wchar_t[50];
    //start parsing

    int fileIndex = 0;
    do
    {
        int  length = 0;
        ignoreChar(readBuffer, '\n', length);//skip first line
        readBuffer++;//now on first char of 
        fileIndex += length + 1;

        ignoreChar(readBuffer, ',', length); //at the end of the word buffer points to ',' rn
        fileIndex += length + 1;// points to comma 
        //resizeArr(this->Words, this->WordCount);

        if (this->WordCount >= 200000) break;

        for (int i = 0; i < length; i++) //change to WordCount-1 if resizeArr is reimplemented
            this->Words[this->WordCount][i] = (wchar_t)(readBuffer - length)[i];
        this->Words[this->WordCount][length] = L'\0';
        this->WordCount++;

    } while (fileIndex < FileSize);

    for (long long int currentWord = 1; currentWord < this->WordCount; currentWord++)
    {
        wchar_t* key = this->Words[currentWord];
        long long int compWord = currentWord - 1;
        while (compWord >= 0)
        {
            int i = 0, cmp = 0;
            while (Words[compWord][i] != L'\0' && key[i] != L'\0')
            {
                if (key[i] < Words[compWord][i])
                {
                    cmp = -1;
                    break;
                }
                if (key[i] > Words[compWord][i])
                {
                    cmp = 1;
                    break;
                }
                i++;
            }
            if (cmp == 0)
                cmp = (key[i] == L'\0') ? ((Words[compWord][i] == L'\0') ? 0 : -1) : 1;

            if (cmp >= 0) break;//found pos

            this->Words[compWord + 1] = this->Words[compWord];//shit arr right
            compWord--;
        }
        this->Words[compWord + 1] = key; //place key
    }


    return;

}

//bool SpellCheck::isWord(wchar_t* target)
//{
//	if (target[0] >= 'a' && target[0] <= 'z')
//		target[0] -= 32;
//
//	for (int i = 0; i < WordCount; i++)
//		if (areEqual(Words[i], target)) return true;
//
//	return false;
//}

bool SpellCheck::isWord(wchar_t* target)
{
    if (target[0] >= 'a' && target[0] <= 'z')
        target[0] -= 32;

    int start = 0;
    int end = WordCount - 1;

    while (start <= end)
    {
        int mid = (start + end) / 2;
        int i = 0;
        int result = 0;


        while (Words[mid][i] != L'\0' && target[i] != L'\0')
        {



            if (target[i] < Words[mid][i])
            {
                result = -1;
                break;
            }
            if (target[i] > Words[mid][i])
            {
                result = 1;
                break;

            }
            i++;
        }

        if (result == 0)
        {
            if (target[i] == L'\0' && Words[mid][i] == L'\0') return true;
            else if (target[i] == L'\0') result = -1; //taget is smaller than word must be to the left
            else result = 1;
        }

        if (result < 0) end = mid - 1; //erase the second have of arr
        else start = mid + 1;//earse the first half of arr


    }



    return false;
}

struct Stats
{
    int NumberOfChars;
    int NumberOfWords;
    int NumberOfSpaces;
    int NumberOfSentences;

    Stats();
    int CountWords(wchar_t delim = L' ');
    int CountSentences(wchar_t delim = L'.');
    int CountChars();
    int CountSpaces(wchar_t delim = L' ');
    void BuildStats();
    static void PaintStats(HDC& hdc, PAINTSTRUCT& ps, HWND& hWnd);

};






int Stats::CountSentences(wchar_t delim)
{
    if (!Page::SetUpDone) return -1;

    //count spaces
    int spaces = 0;

    int pageCount = Document::doc[Document::currentDoc].getPageCount();
    for (int currentPage = 0; currentPage < pageCount; currentPage++)
    {
        Col* colsptr = Document::doc[Document::currentDoc].getPagePtr(currentPage)->getColPtr();
        int colNumber = Page::cols;
        //colsptr is a ptr to all cols in the current page

        for (int currentCol = 0; currentCol < colNumber; currentCol++)
        {
            Line* Lines = colsptr[currentCol].lines;
            int LinesFilled = colsptr[currentCol].linesFilled;
            for (int currentLine = 0; currentLine <= LinesFilled; currentLine++)
            {
                int i = 0;
                while (colsptr[currentCol].lines[currentLine].chars[i] != L'\0')
                {
                    if (colsptr[currentCol].lines[currentLine].chars[i] == delim || colsptr[currentCol].lines[currentLine].chars[i] == L'!' || colsptr[currentCol].lines[currentLine].chars[i] == L'?')
                    {
                        wchar_t nextChar = colsptr[currentCol].lines[currentLine].chars[i + 1];

                        if (nextChar == L' ' || nextChar == L'\0')
                            spaces++;
                    }
                    i++;
                }
                //spaces++;//catch last word for each line 
                //strictly only count full stops to indicate end of sentences
            }

        }

    }

    return spaces;
}


int Stats::CountWords(wchar_t delim)
{

    if (!Page::SetUpDone) return -1;

    //count spaces
    int spaces = 0;



    int pageCount = Document::doc[Document::currentDoc].getPageCount();
    for (int currentPage = 0; currentPage < pageCount; currentPage++)
    {
        Col* colsptr = Document::doc[Document::currentDoc].getPagePtr(currentPage)->getColPtr();
        int colNumber = Page::cols;
        //colsptr is a ptr to all cols in the current page

        for (int currentCol = 0; currentCol < colNumber; currentCol++)
        {
            Line* Lines = colsptr[currentCol].lines;
            int LinesFilled = colsptr[currentCol].linesFilled;
            for (int currentLine = 0; currentLine <= LinesFilled; currentLine++)
            {
                int i = 0;
                bool inWord = false;
                while (colsptr[currentCol].lines[currentLine].chars[i] != L'\0')
                {

                    if (colsptr[currentCol].lines[currentLine].chars[i] != delim)
                    {
                        if (!inWord)
                        {
                            spaces++;
                            inWord = true;
                        }//do nothing if we were already inside a word
                    }
                    else // if space found
                    {
                        inWord = false;
                    }

                    i++;
                }
                //spaces++;//catch last word for each line 
            }

        }

    }

    return spaces;
}


int Stats::CountChars()
{

    if (!Page::SetUpDone) return -1;

    //count chars
    int chars = 0;

    int pageCount = Document::doc[Document::currentDoc].getPageCount();
    for (int currentPage = 0; currentPage < pageCount; currentPage++)
    {
        Col* colsptr = Document::doc[Document::currentDoc].getPagePtr(currentPage)->getColPtr();
        int colNumber = Page::cols;
        //colsptr is a ptr to all cols in the current page

        for (int currentCol = 0; currentCol < colNumber; currentCol++)
        {
            Line* Lines = colsptr[currentCol].lines;
            int LinesFilled = colsptr[currentCol].linesFilled;
            for (int currentLine = 0; currentLine <= LinesFilled; currentLine++)
            {
                chars += colsptr[currentCol].lines[currentLine].length;
                //colsptr[currentCol].lines[currentLine].length stores index of last char hence +1
                //nvm +1 fucks it
            }

        }

    }

    return chars;

}
int Stats::CountSpaces(wchar_t delim)
{

    if (!Page::SetUpDone) return -1;

    //count spaces
    int spaces = 0;


    int pageCount = Document::doc[Document::currentDoc].getPageCount();
    for (int currentPage = 0; currentPage < pageCount; currentPage++)
    {
        Col* colsptr = Document::doc[Document::currentDoc].getPagePtr(currentPage)->getColPtr();
        int colNumber = Page::cols;
        //colsptr is a ptr to all cols in the current page

        for (int currentCol = 0; currentCol < colNumber; currentCol++)
        {
            Line* Lines = colsptr[currentCol].lines;
            int LinesFilled = colsptr[currentCol].linesFilled;
            for (int currentLine = 0; currentLine <= LinesFilled; currentLine++)
            {
                int i = 0;
                while (colsptr[currentCol].lines[currentLine].chars[i] != L'\0')
                {
                    if (colsptr[currentCol].lines[currentLine].chars[i] == delim) spaces++;
                    i++;
                }
                //spaces++;//catch last word for each line 
            }

        }

    }

    return spaces;
}

Stats::Stats()
{
    BuildStats();

}

void Stats::BuildStats()
{
    /*Display a persistent statistics panel showing real-time metrics. - Characters (with and without spaces)
    - Words
    - Sentences
    - Pages (based on the document's actual page count)
    - Estimated reading time (assume an average reading speed of 200 words per minute)
    These statistics update instantly as the user types or performs any modification to the text.*/
    //could make word parsing better 

    this->NumberOfChars = CountChars();
    this->NumberOfWords = CountWords();
    this->NumberOfSpaces = CountSpaces();
    this->NumberOfSentences = CountSentences();

}

void Stats::PaintStats(HDC& hdc, PAINTSTRUCT& ps, HWND& hWnd)
{
    //Display stats and footer

    RECT rect;
    GetClientRect(hWnd, &rect);

    Stats Footer;
    int TotalPages = Document::doc[Document::currentDoc].getPageCount();
    int CharsNoSpaces = Footer.NumberOfChars - Footer.NumberOfSpaces;

    int ReadTimeSeconds = (Footer.NumberOfWords * 60) / 200;
    int ReadTimeMinutes = ReadTimeSeconds / 60;
    int ReadTimeRemaining = ReadTimeSeconds % 60;

    wchar_t StatsBuffer[500];
    int i = 0;
    int j = 0;
    wchar_t* NumStr = nullptr;

    const wchar_t* Str1 = L"Chars: ";
    j = 0;
    while (Str1[j] != L'\0') StatsBuffer[i++] = Str1[j++];

    NumStr = intToStr(Footer.NumberOfChars);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str2 = L" | Chars (No Spaces): ";
    j = 0;
    while (Str2[j] != L'\0') StatsBuffer[i++] = Str2[j++];

    NumStr = intToStr(CharsNoSpaces);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str3 = L" | Words: ";
    j = 0;
    while (Str3[j] != L'\0') StatsBuffer[i++] = Str3[j++];

    NumStr = intToStr(Footer.NumberOfWords);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str4 = L" | Sentences: ";
    j = 0;
    while (Str4[j] != L'\0') StatsBuffer[i++] = Str4[j++];

    NumStr = intToStr(Footer.NumberOfSentences);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str5 = L" | Pages: ";
    j = 0;
    while (Str5[j] != L'\0') StatsBuffer[i++] = Str5[j++];

    NumStr = intToStr(TotalPages);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str6 = L" | Est. Read Time: ";
    j = 0;
    while (Str6[j] != L'\0') StatsBuffer[i++] = Str6[j++];

    NumStr = intToStr(ReadTimeMinutes);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str7 = L"m ";
    j = 0;
    while (Str7[j] != L'\0') StatsBuffer[i++] = Str7[j++];

    NumStr = intToStr(ReadTimeRemaining);
    j = 0;
    while (NumStr[j] != L'\0') StatsBuffer[i++] = NumStr[j++];
    delete[] NumStr;

    const wchar_t* Str8 = L"s\0";
    j = 0;
    while (Str8[j] != L'\0') StatsBuffer[i++] = Str8[j++];

    StatsBuffer[i] = L'\0';

    int FooterX = 50;
    int FooterY = rect.bottom - 40;

    wchar_t CurrentPageNumber[12];

    j = 0;

    for (j = 0; j < 5; j++) CurrentPageNumber[j] = L'-';
    NumStr = intToStr(Document::doc[Document::currentDoc].getCurrentPage() + 1);
    for (int k = 0; NumStr[k] != '\0'; k++) CurrentPageNumber[j++] = NumStr[k];
    for (j; j < 12; j++) CurrentPageNumber[j] = L'-';
    CurrentPageNumber[11] = '\0';
    delete[] NumStr;




    wchar_t CurrentDoc[12] = { '\0' };
    const wchar_t FormatStr[5] = L"Doc[";


    for (j = 0; j < 4; j++) CurrentDoc[j] = FormatStr[j];
    NumStr = intToStr(Document::currentDoc + 1);
    for (int k = 0; NumStr[k] != '\0'; k++) CurrentDoc[j++] = NumStr[k];
    CurrentDoc[j++] = L'/';
    delete[] NumStr;
    NumStr = intToStr(Document::maxDocs);
    for (int k = 0; NumStr[k] != '\0'; k++) CurrentDoc[j++] = NumStr[k];
    delete[] NumStr;
    CurrentDoc[j++] = L']';
    CurrentDoc[11] = '\0';


    TextOutW(hdc, FooterX, FooterY, StatsBuffer, i);
    TextOutW(hdc, rect.right / 8, rect.bottom - 80, CurrentDoc, 12);
    TextOutW(hdc, rect.right / 2, rect.bottom - 80, CurrentPageNumber, 12);


}







int strToInt(const wchar_t* str) {
    int i = 0;
    int result = 0;
    int sign = 1;

    if (str[i] == '-') {
        sign = -1;
        i++;
    }

    while (str[i] != '\0' && str[i] != '\r' && str[i] != '\n') {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * 10 + (str[i] - '0');
        }
        else {
            return result;//-1 fucks up autoSave
        }
        i++;
    }

    return result * sign;
}

void ClearBuffer(wchar_t* str, int size)
{
    for (int i = 0; i < size; i++) str[i] = '\0';
}

int getLength(const wchar_t* str)
{
    if (str == nullptr) return 0;

    int i = 0;
    while (str[i] != '\0') i++;
    return i;
}

void copyString(const wchar_t* str, wchar_t* Buffer, int size) {

    if (!str)
        return;

    for (int i = 0; i < size /*&& str[i-1]!='\0'*/; i++)
    {
        *(Buffer + i) = *(str + i);
        if (Buffer[i] == '\0') return;
    }


}

wchar_t* intToStr(int num)
{

    int temp = num;
    int i = 0;

    if (num == 0) {
        wchar_t* zero = new wchar_t[2];
        zero[0] = L'0';
        zero[1] = L'\0';
        return zero;
    }


    while (temp != 0)
    {
        i++;
        temp /= 10;
    }

    wchar_t* str = new wchar_t[i + 1];
    temp = i;
    i--;
    while (num != 0 && i > -1)
    {
        *(str + i) = num % 10 + L'0';
        num /= 10;
        i--;
    }

    str[temp] = L'\0';
    return str;
}
void SpellCheckFunc(HDC& hdc, wchar_t* renderBuffer, int bufferIndex, int x, int y)
{


    int i = 0;
    bool inWord = false;
    int wordStart = 0;
    int wordLen = 0;
    wchar_t wordBuf[100] = {};

    while (i < bufferIndex)
    {
        wchar_t ch = renderBuffer[i];

        if (ch != L' ' && ch != L'\0')
        {
            if (!inWord)
            {
                wordStart = i;
                wordLen = 0;
                inWord = true;
            }

            wordBuf[wordLen] = ch;
            wordLen++;
        }
        else if (inWord) //we were in word but not anymore
        {
            wordBuf[wordLen] = L'\0';

            wchar_t lower[100] = {};
            for (int w = 0; w < wordLen; w++)
                lower[w] = (wordBuf[w] >= L'A' && wordBuf[w] <= L'Z') ? wordBuf[w] + 32 : wordBuf[w];
            lower[wordLen] = L'\0';

            if (!SpellCheck::dictionary->isWord(lower)) //if not a word do this
            {
                SIZE before, wordSize;
                GetTextExtentPoint32W(hdc, renderBuffer, wordStart, &before);
                GetTextExtentPoint32W(hdc, renderBuffer + wordStart, wordLen, &wordSize);

                SetBkMode(hdc, OPAQUE);
                SetBkColor(hdc, RGB(180, 0, 0));
                TextOutW(hdc, x + before.cx, y, renderBuffer + wordStart, wordLen);
                SetBkMode(hdc, TRANSPARENT);
            }

            inWord = false;
            wordLen = 0;
            wordBuf[0] = L'\0';
        }

        i++;
    }
}
bool areEqual(const wchar_t* s1, const wchar_t* s2) {


    if (!s1 || !s2) //check for nullptrs
        return false;

    int size1 = getLength(s1);
    int size2 = getLength(s2);
    if (size1 != size2)
        return false;
    else
        for (int i = 0; i < size1; i++)
            if (*(s1 + i) != *(s2 + i))
                return false;


    return true;

}
int findSubstring(const wchar_t* str, wchar_t* substring) {

    int subSize = getLength(substring);
    int size = getLength(str);

    if (subSize == 0)
        return -1;

    bool foundMatch = false;
    int startIndex = 0;

    for (int i = 0; i < size; i++) {
        int j = 0;
        if (*(str + i) == *(substring + j)) {
            startIndex = i;
            for (j = 0; j < subSize; j++, i++) {

                if (*(str + i) != *(substring + j)) {
                    i -= 1;
                    break;

                }

                if (j + 1 == subSize)
                    foundMatch = true;
            }//j loop
        }//if statement

        if (foundMatch)
            return startIndex;
    }//i loop

    if (!foundMatch)
        return -1;


}
void ResizeArr(int*& arr, int& size)
{
    int* newArr = new int[size + 1];
    for (int i = 0; i < size; i++)
        newArr[i] = arr[i];
    size++;
    delete arr;
    arr = newArr;
}
void Searchfunc(HDC& hdc, wchar_t*& Inputbuffer, int& InputSize, Col* Coll, int i, int k, int j, wchar_t* renderBuffer, int& renderSize, int& x, int& y, int& bufferIndex)
{




    TextOutW(hdc, 50, 300, L"Enter String to find\0", 22);
    int searchBufferSize = 500;
    wchar_t* searchBuffer = new wchar_t[searchBufferSize];
    copyString(Inputbuffer, searchBuffer, 500);
    int indexSize = 1;
    int* indicies = new int[indexSize];
    int offset = 0;
    offset = findSubstring(Coll[j].lines[k].chars, searchBuffer);
    int searchLength = getLength(searchBuffer);
    int iteration = 1;
    bool fuckThisShit = false;
    indicies[0] = offset;


    if (offset != -1)//if we found a match keep looking for more matches
        while (offset + searchLength <= Page::charsPerLine && offset != -1)
        {
            //offset = (offset + searchLength >= lineLen) ? -1 : offset + searchLength + findSubstring(Coll[j].lines[k].chars + offset + searchLength, searchBuffer);
            int tempOffset = findSubstring(Coll[j].lines[k].chars + offset + searchLength, searchBuffer);
            if (tempOffset == -1) break;
            offset = offset + searchLength + tempOffset;
            if (offset != -1)
            {
                // if (fuckThisShit) //only resize if the first index is already full
                ResizeArr(indicies, indexSize);
                //makes sure size is exact


                indicies[indexSize - 1] = offset;


                fuckThisShit = true;
            }
            iteration++;
        }


    for (int i = 0; i < indexSize; i++)
        if (indicies[i] != -1)
        {
            //im actually gonna fking cry bro 
            SIZE size, fuckmyLife;

            GetTextExtentPoint32W(hdc, renderBuffer, indicies[i], &size);
            GetTextExtentPoint32W(hdc, renderBuffer + indicies[i], getLength(searchBuffer), &fuckmyLife);

            TextOutW(hdc, x, y, renderBuffer, indicies[i]);
            SetBkMode(hdc, OPAQUE);
            SetBkColor(hdc, 0xFF7F7F);//pinkish red

            TextOutW(hdc, x + size.cx, y, renderBuffer + indicies[i], getLength(searchBuffer));
            SetBkMode(hdc, TRANSPARENT);

            TextOutW(hdc, x + size.cx + fuckmyLife.cx, y, renderBuffer + indicies[i] + getLength(searchBuffer), (bufferIndex)-(indicies[i] + getLength(searchBuffer)));
        }
    delete searchBuffer;
    delete[] indicies;
    indicies = nullptr;
    searchBuffer = nullptr;
    //Search = false;
}
void SetUpPage(HDC& hdc)
{
    if (Page::CurrentSetUpVar == 0)
        TextOutW(hdc, 50, 50, L"Enter value for number of cols on a page: ", 43);
    else if (Page::CurrentSetUpVar == 1)
        TextOutW(hdc, 50, 50, L"Enter value for number of Lines on a page: ", 44);
    else
        TextOutW(hdc, 50, 50, L"Enter value for number of charachters per Line on a page: ", 59);
}
void paint(HDC& hdc, PAINTSTRUCT& ps, HWND& hWnd, wchar_t* Inputbuffer, int InputSize)
{
    //set background color
    RECT rect;
    GetClientRect(hWnd, &rect);
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 40));
    FillRect(hdc, &rect, bgBrush);
    DeleteObject(bgBrush);

    //set text settings
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));


    //set Font
    HFONT font = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Trebuchet MS");
    SelectObject(hdc, font);


    if (!Page::SetUpDone) {
        SetUpPage(hdc);
    }
    if (!Page::SetUpDone)   //output the buffer 
        TextOutW(hdc, 50, 100, Inputbuffer, InputSize);

    //L means wide String treat every char as 2 bytes
    // LPCWSTR doesnt work cuz  LPCWSTR is a pointer type
   // if(typed)



    //ouput the document

    if (Page::SetUpDone) {

        bool Search = Document::doc[Document::currentDoc].getPagePtr(Document::doc[Document::currentDoc].getCurrentPage())->searching;
        int leftMargin = 50;//px
        int topMargin = 50;//px
        int windowWidth = rect.right - rect.left;
        int colWidth = (windowWidth - 2 * leftMargin) / Page::cols;
        //int colWidth = 350;
        int lineHeight = 20;
        int pagePadding = 120;
        int pageHeight = lineHeight * Page::lines;
        int Bufferx, buffery;
        SIZE AHHH;


        int pageCount = Document::doc[Document::currentDoc].getPageCount();
        for (int i = 0; i < pageCount; i++)
        {
            int colCount = Document::doc[Document::currentDoc].getPagePtr(i)->getColCount();

            //  if(GetKeyState(VK_MENU) & 0x8000)
            //  Document::doc[Document::currentDoc].getPagePtr(i)->BuildTable();

            for (int j = 0; j < colCount; j++)
            {
                //int numberOfgetFails = 0;
                Col* Coll = Document::doc[Document::currentDoc].getPagePtr(i)->getColPtr();
                int lineCount = Coll[j].linesFilled;
                for (int k = 0; k <= lineCount; k++)
                {

                    // bool ValidWriteAddres = false;
                    int x = leftMargin + j * colWidth;
                    int y = (topMargin + k * lineHeight) + i * (pageHeight + pagePadding);


                    //handle alignment on a per line basis
                    int lineLen = getLength(Coll[j].lines[k].chars);
                    int alignMode = Coll[j].lines[k].currentAlignment;

                    wchar_t renderBuffer[500] = { 0 };
                    int bufferIndex = 0;

                    if (alignMode == 2) //right
                    {
                        int emptySpaces = Page::charsPerLine - lineLen;
                        if (emptySpaces < 0) emptySpaces = 0;

                        // add spaces
                        for (int space = 0; space < emptySpaces; space++)
                            renderBuffer[bufferIndex++] = L' ';

                        //add chars
                        for (int chars = 0; chars < lineLen; chars++) renderBuffer[bufferIndex++] = Coll[j].lines[k].chars[chars];
                    }
                    else if (alignMode == 1) //center
                    {
                        int emptySpaces = (Page::charsPerLine - lineLen) / 2;
                        if (emptySpaces < 0) emptySpaces = 0;

                        // add spaces
                        for (int space = 0; space < emptySpaces; space++)
                            renderBuffer[bufferIndex++] = L' ';

                        //add chars
                        for (int chars = 0; chars < lineLen; chars++) renderBuffer[bufferIndex++] = Coll[j].lines[k].chars[chars];
                    }
                    else if (alignMode == 0) // left aligned
                    {

                        for (int chars = 0; chars < lineLen; chars++) renderBuffer[bufferIndex++] = Coll[j].lines[k].chars[chars];
                    }
                    else
                    {
                        // Stats temp; 

                         //in justified alignment the total extra space needed
                         //is divided equally among all the words

                        int totalExtraNeeded = Page::charsPerLine - lineLen;

                        if (totalExtraNeeded > 0) {
                            int spaceCount = 0;

                            for (int c = 0; c < lineLen; c++) {
                                if (Coll[j].lines[k].chars[c] == L' ') spaceCount++;
                            }

                            int extraPerGap = spaceCount > 0 ? totalExtraNeeded / spaceCount : 0;
                            int remainder = spaceCount > 0 ? totalExtraNeeded % spaceCount : 0;

                            for (int c = 0; c < lineLen; c++) {
                                renderBuffer[bufferIndex++] = Coll[j].lines[k].chars[c];

                                if (Coll[j].lines[k].chars[c] == L' ') {//if space found 

                                    for (int s = 0; s < extraPerGap; s++) renderBuffer[bufferIndex++] = L' '; //add extra space to output

                                    if (remainder > 0) {
                                        renderBuffer[bufferIndex++] = L' ';
                                        remainder--;
                                    }//append extra spaces to the end of lines 

                                }

                            }//for loop
                        }//if need to justify 
                        else
                        {
                            for (int chars = 0; chars < lineLen; chars++) renderBuffer[bufferIndex++] = Coll[j].lines[k].chars[chars];
                        }//if you dont need any extra space then just print left aligned 
                    }


                    if (Search)
                    {
                        Searchfunc(hdc, Inputbuffer, InputSize, Coll, i, k, j, renderBuffer, bufferIndex, x, y, bufferIndex);
                    }
                    else if (1)
                        SpellCheckFunc(hdc, renderBuffer, bufferIndex, x, y);

                    TextOutW(hdc, x, y, renderBuffer, bufferIndex);
                    Bufferx = x;
                    buffery = y;
                    GetTextExtentPoint32W(hdc, renderBuffer, getLength(renderBuffer), &AHHH);

                    /* if (!(getLength(Coll[j].lines[k].chars)>2))
                           numberOfgetFails++;

                   if(numberOfgetFails==1)
                       TextOutW(hdc, x+1, y, Inputbuffer, InputSize);*/
                }

                if (!Search && i == Document::doc[Document::currentDoc].getCurrentPage() && j == Document::doc[Document::currentDoc].getPagePtr(Document::doc[Document::currentDoc].getCurrentPage())->currentCol)
                    TextOutW(hdc, Bufferx + AHHH.cx, buffery, Inputbuffer, getLength(Inputbuffer));
            }


        }

        Stats::PaintStats(hdc, ps, hWnd);

    }

    DeleteObject(font);
    EndPaint(hWnd, &ps);
}
void AutoSave()//dont fucking touch this func anymore 
{ //fuck saving space everyone has 1tb hard drives now anyways
    static int SaveCounter = 0;
    const wchar_t* IndexFileName = L"AutoSaveIndex.txt\0";
    HANDLE IndexFile = CreateFileW(IndexFileName, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

    if (IndexFile != INVALID_HANDLE_VALUE)
    {
        unsigned long FileSize = GetFileSize(IndexFile, NULL); //what in the fk does high order double word even fucking mean
        // returns FileSize in bytes
        // unsigned Long =Dword 

        if (FileSize == INVALID_FILE_SIZE)
        {
            CloseHandle(IndexFile);
            return;
        }

        wchar_t Lines[11][100] = { 0 };

        wchar_t* SaveCountStr = intToStr(SaveCounter);
        copyString((const wchar_t*)SaveCountStr, (wchar_t*)Lines[0], 100);
        wchar_t* buffer = new wchar_t[FileSize / 2 + 1]; //File contains w chars each contains 2 bytes 
        //File Size is the size of files in bytes
        // = chars*2
        for (int i = 0; i < FileSize / 2 + 1; i++) buffer[i] = '\0';
        unsigned long bytesRead;
        int linesRecorded = 0;


        if (FileSize == 0) {
            linesRecorded = 1; //make sure code doesnt shit itself when first creating index
        }

        if (!ReadFile(IndexFile, buffer, FileSize, &bytesRead, NULL)) //both params cant be null but it works for some reason
        {
            delete[] buffer;
            CloseHandle(IndexFile);
            return;
        }
        if (FileSize > 0) {
            buffer[FileSize / 2] = L'\0';
        }


        int i = 0, j = 0;
        int lineNumber = 0;
        while (buffer[i] != '\0' && lineNumber < 11)
        {
            //Lines[lineNumber][j++] = buffer[i];

            if (buffer[i] == '\n')
            {
                Lines[lineNumber][j] = '\0';
                lineNumber++;
                j = 0;
                linesRecorded++;
            }
            else
            {
                Lines[lineNumber][j++] = buffer[i];
            }


            i++;
        }//after this loop lines contain the names of files in Index and lines[0] stores autoSaveCount

        if (j > 0) {
            Lines[lineNumber][j] = '\0';
            linesRecorded++;
        }

        SaveCounter = strToInt((const wchar_t*)Lines[0]);

        if (linesRecorded == 11) //delete oldest file 
        {
            wchar_t deleteFile[100];
            copyString(Lines[1], deleteFile, 100);
            int i = 0;
            /*int check;
            do
            {
                deleteFile[i] = Lines[1][i++];
                 check = i - 1 >= 0 ? i - 1 : 0;

            } while (Lines[1][check] != '\0');*/


            if (!DeleteFileW((wchar_t*)deleteFile))
            {
                CloseHandle(IndexFile);
                return; //if delete fails return 
            }


            i = 1;
            while (i < 10) //shift arr
            {
                copyString((const wchar_t*)Lines[i + 1], (wchar_t*)Lines[i], 100);
                i++;
            }
            linesRecorded = 10;
        }

        //save current doc[currentDoc] 






        wchar_t autoSaveName[100] = L"autosave_";
        wchar_t* NumStr = intToStr(SaveCounter + 1);
        SaveCounter++;
        i = 9;

        for (int k = 0; NumStr[k] != L'\0'; k++)
            autoSaveName[i++] = NumStr[k]; //doesnt fking work 
        delete[] NumStr;

        autoSaveName[i++] = L'.';
        autoSaveName[i++] = L't';
        autoSaveName[i++] = L'x';
        autoSaveName[i++] = L't';
        autoSaveName[i] = L'\0';


        HANDLE SaveFile = CreateFileW((wchar_t*)autoSaveName, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);


        int pageCount = Document::doc[Document::currentDoc].getPageCount();

        for (int currentPage = 0; currentPage < pageCount; currentPage++)
        {
            Col* colsptr = Document::doc[Document::currentDoc].getPagePtr(currentPage)->getColPtr();
            int colNumber = Page::cols;
            //colsptr is a ptr to all cols in the current page

            for (int currentCol = 0; currentCol < colNumber; currentCol++)
            {
                Line* Lines = colsptr[currentCol].lines;
                int LinesFilled = colsptr[currentCol].linesFilled;
                for (int currentLine = 0; currentLine < LinesFilled; currentLine++)
                {
                    unsigned long bytesWritten;
                    int i = 0;
                    int lineLen = getLength(Lines[currentLine].chars);

                    if (lineLen == 0) {
                        unsigned long bytesWritten;
                        wchar_t newline = L'\n';
                        WriteFile(SaveFile, &newline, sizeof(wchar_t), &bytesWritten, NULL);
                        continue;
                    }

                    wchar_t* lineBuffer = new wchar_t[lineLen + 1];
                    lineBuffer[lineLen] = L'\0';
                    copyString(Lines[currentLine].chars, lineBuffer, lineLen);

                    while (lineBuffer[i] != '\0')
                    {
                        i++;
                        if (lineBuffer[i] == '\0') {
                            lineBuffer[i] = '\n';
                            break;
                        }
                    }


                    WriteFile(SaveFile, lineBuffer, (lineLen + 1) * sizeof(wchar_t), &bytesWritten, NULL);
                    delete[] lineBuffer;
                }

            }

        }


        CloseHandle(SaveFile);
        int k;
        for (k = 0; autoSaveName[k] != '\0'; k++)
            Lines[linesRecorded][k] = autoSaveName[k];
        Lines[linesRecorded][k] = '\0';
        linesRecorded++;


        //this is fucked
        SetFilePointer(IndexFile, 0, NULL, FILE_BEGIN);
        SetEndOfFile(IndexFile); //wipe file 
        const wchar_t* saves = intToStr(SaveCounter);
        copyString(saves, (wchar_t*)Lines[0], 100);
        delete[] saves;
        //this is fking garbage 
        for (int i = 0; i < linesRecorded; i++)
        {
            if (Lines[i][0] == L'\0') continue;
            unsigned long BytesWritten;
            int j = 0;
            if (j > 10) break;
            while (Lines[i][j] != '\0') j++;
            Lines[i][j] = '\n';

            WriteFile(IndexFile, Lines[i], (j + 1) * sizeof(wchar_t), &BytesWritten, NULL);
            Lines[i][j] = '\0';
        }

    }// orignal valid handle check 




    CloseHandle(IndexFile);
}
void ParseInput(WPARAM wParam, wchar_t* Inputbuffer, const int& InputSize, wchar_t* WordBuffer, int& WordLen, const int& WordBufferSize)
{
    if (GetKeyState(VK_CONTROL) & 0x8000) {
        // break;
        return;
    }


    bool Search = Document::doc != nullptr && Page::SetUpDone && Document::doc[Document::currentDoc].getPagePtr(Document::doc[Document::currentDoc].getCurrentPage())->searching;
    static int Index = 0;
    wchar_t input = (wchar_t)wParam;
    static bool isIndexNegative = false;



    //parsing input
    if (input == VK_BACK) {

        /* if (WordLen > 0)
             WordBuffer[--WordLen] = L'\0';*/

             //WHY THE FUCK DOES IT NOT WORK HERE BUT WORK THERE 
             //ITS THE SAME FUCKING CODE 



        --Index;
        if (Index == -1)
        {
            Index = 0;
            isIndexNegative = true;
        }
        Inputbuffer[Index] = '\0';
        if (isIndexNegative && !Search)
            Document::BackSpace();


        // Inputbuffer[Index + 1] = '\0';
    }
    else
    {
        isIndexNegative = false;
        Inputbuffer[Index++] = (wchar_t)wParam;
        if (Index == InputSize - 1) Index = 0;
    }

    Inputbuffer[Index + 1] = '\0';
    //Inputbuffer[Index + 2] = '\0';






    if (input == L'\r')//carriage return enter key
    {
        if (!Page::SetUpDone)
        {
            int size = strToInt(Inputbuffer);


            if (size < 0)
            {
                ClearBuffer(Inputbuffer, InputSize);
                copyString(L"Invalid input\0", Inputbuffer, InputSize);
                return;
            }//handle invalid inputs

            if (Page::CurrentSetUpVar == 0)
            {
                Page::cols = size;
                Page::CurrentSetUpVar++;

            }
            else if (Page::CurrentSetUpVar == 1)
            {
                Page::lines = size;
                Page::CurrentSetUpVar++;
            }
            else
            {
                Page::charsPerLine = size;
                Page::SetUpDone = true;
                Document::doc = new Document[Document::DocumentCount];
            }

        }//set up Page



   /* else
    {
        int k = 0;
        int l = 0;
        while (Inputbuffer[k] != '\0' && Inputbuffer[k] != '\r')
        {
            Wordbuffer[l++] = Inputbuffer[k++];
            if (Inputbuffer[k] == ' ' || Inputbuffer[k] == '\0' || Inputbuffer[k] == '\r') {

                Wordbuffer[l] = '\0';

                for (int i = 0; i < l; i++)
                    Document::doc[Document::currentDoc].insertChar(Wordbuffer[i], getLength(Wordbuffer + i));

                if (Inputbuffer[k] == ' ') {
                    Document::doc[Document::currentDoc].insertChar(L' ', 1);
                    k++;
                }

                l = 0;
                ClearBuffer(Wordbuffer, wordSize);
            }
        }
    }*/

        else
        {
            Page* CurrentPage = Document::doc[Document::currentDoc].getPagePtr(Document::doc[Document::currentDoc].getCurrentPage());
            Col* CurrentCol = &CurrentPage->colsPtr[CurrentPage->currentCol];

            Document::doc[Document::currentDoc].FlushWord(WordBuffer, WordLen);
            Document::doc[Document::currentDoc].newLine(); //literal ball torture right here


            WordLen = 0;
            ClearBuffer(WordBuffer, WordBufferSize);
            ClearBuffer(Inputbuffer, InputSize);
        }

        ClearBuffer(Inputbuffer, InputSize);
        Index = 0;

    } //if enter key pressed


    else if (Page::SetUpDone && !Search)
    {
        Page* CurrentPage = Document::doc[Document::currentDoc].getPagePtr(Document::doc[Document::currentDoc].getCurrentPage());
        Col* CurrentCol = &CurrentPage->colsPtr[CurrentPage->currentCol];
        Line* CurrentLine = &CurrentCol->lines[CurrentCol->linesFilled];

        if (input == L' ')
        {
            isIndexNegative = false;
            Document::doc[Document::currentDoc].FlushWord(WordBuffer, WordLen);

            if (CurrentLine->length < Page::charsPerLine)
                Document::doc[Document::currentDoc].insertChar(L' ');

            WordLen = 0;
            ClearBuffer(WordBuffer, WordBufferSize);

            Index = 0;
            ClearBuffer(Inputbuffer, InputSize);

        }
        else if (input == VK_BACK)
        {
            if (WordLen > 0)
                WordBuffer[--WordLen] = L'\0';//why 

        }
        else
        {

            WordBuffer[WordLen++] = input;
            WordBuffer[WordLen] = L'\0';
        }
    }

    //im gonna fking cry x2

}
void buildTabeOfContents(HDC& hdc, HWND& hWnd)
{
    RECT rect;
    GetClientRect(hWnd, &rect);

    //st bk
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 40));
    FillRect(hdc, &rect, bgBrush);
    DeleteObject(bgBrush);

    //set text settings
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    //set font
    HFONT font = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Trebuchet MS");
    SelectObject(hdc, font);

    Document* CurrentDoc = &(Document::doc[Document::currentDoc]);
    int PageCount = CurrentDoc->getPageCount();
    int x = rect.right / 3;
    int y = 100;

    SIZE FML;
    GetTextExtentPoint32W(hdc, L"TABLE OF CONTENTS\0", 19, &FML);

    TextOutW(hdc, x, y, L"TABLE OF CONTENTS\0", 19);
    TextOutW(hdc, x, y + FML.cy, L"-----------------------------------------\0", 43);

    for (int i = 0; i < PageCount; i++)
    {
        SIZE s;
        SIZE S_numstr;
        SIZE S_Format;
        SIZE space;
        wchar_t spacech = L' ';
        wchar_t* numstr = intToStr(i + 1);
        wchar_t Format[20] = L"..............Page\0"; \
            GetTextExtentPoint32W(hdc, numstr, getLength(numstr), &S_numstr);
        GetTextExtentPoint32W(hdc, Format, getLength(Format), &S_Format);
        GetTextExtentPoint32W(hdc, &spacech, 1, &space);




        CurrentDoc->getPagePtr(i)->BuildTable();
        GetTextExtentPoint32W(hdc, CurrentDoc->getPagePtr(i)->TableOfContents, getLength(CurrentDoc->getPagePtr(i)->TableOfContents), &s);
        TextOutW(hdc, x, y + ((i + 2) * s.cy), numstr, getLength(numstr));
        TextOutW(hdc, x + S_numstr.cx + space.cx, y + ((i + 2) * s.cy), CurrentDoc->getPagePtr(i)->TableOfContents, getLength(CurrentDoc->getPagePtr(i)->TableOfContents));
        TextOutW(hdc, x + S_numstr.cx + space.cx + s.cx, y + ((i + 2) * s.cy), Format, 20);
        TextOutW(hdc, x + S_numstr.cx + space.cx + s.cx + S_Format.cx, y + ((i + 2) * s.cy), numstr, getLength(numstr));

        delete[] numstr;
    }



    DeleteObject(font);
    //deletion is handled by buildtable and the destructor of the page

    return;

}