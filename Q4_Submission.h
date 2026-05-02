#pragma once

#include<cmath>
#include <iostream>
#include<fstream>
using namespace std;

class Complex;
class Filter;
class spectrum;
class Whisper;
struct WavHeader;
fstream* returnFile(char* name);
int getLength(const char* str);
bool areEqual(char* s1, char* s2);


class Complex {

private:
    double real;
    double imaginary;

public:

    Complex(double real = 0, double imaginary = 0) :real(real), imaginary(imaginary) {}
    Complex(const Complex& other) :real(other.real), imaginary(other.imaginary) {}
    ~Complex() {}


    Complex operator+(const Complex& other) const
    {
        Complex newNum;
        newNum.real = this->real + other.real;
        newNum.imaginary = this->imaginary + other.imaginary;

        return newNum;

    }
    Complex operator-(const Complex& other) const
    {
        Complex newNum;
        newNum.real = this->real - other.real;
        newNum.imaginary = this->imaginary - other.imaginary;

        return newNum;

    }
    Complex operator*(const Complex& other) const
    {
        Complex newNum;
        newNum.real = (this->real * other.real) - (this->imaginary * other.imaginary);
        newNum.imaginary = (this->real * other.imaginary) + (this->imaginary * other.real);

        return newNum;

    }

    void setImaginary(int imaginary) { this->imaginary = imaginary; }
    void setReal(int real) { this->real = real; }
    double getReal() const { return real; }
    double getImaginary() const { return imaginary; }
    double getMagnitude() const { return sqrt((real * real) + (imaginary * imaginary)); }
    Complex conjugate()  const
    {
        Complex newNum = *this;
        newNum.imaginary = -imaginary;

        return newNum;
    }
};

#pragma once


class Filter {
private:
	float* weights;
	int size;
	int sampleRate;

public:


	Filter(int size, int sampler) :size(size), sampleRate(sampler) {

		weights = new float[size];
		for (int i = 0; i < size; i++)
			weights[i] = 1.0;
		/*for (int i = 0; i < size; i++)
		{

		}*/ //fk this cant really fucking validate now can i 
	}
	~Filter() { delete[] weights; }

	float getWeight(int i) { return weights[i]; }

	//fuck this shit
	void   lowPass(float cutoff) {

		//bins divide frequency as index 0: 0hz
		// index 1: sampleRate/paddedSize Hz
		// index 2: 2*sampleRate/paddedSize Hz


		//to find index cutt off frequency*padedSize/sampleRate

		int index = (cutoff * size) / sampleRate;

		for (int i = index + 1; i < size; i++)
			weights[i] = 0.0;

	}


	void highPass(float cutoff) {
		//bins divide frequency as index 0: 0hz
			// index 1: sampleRate/paddedSize Hz
			// index 2: 2*sampleRate/paddedSize Hz


			//to find index cutt off frequency*padedSize/sampleRate

		int index = (cutoff * size) / sampleRate;

		for (int i = 0; i <= index; i++)
			weights[i] = 0.0;
	}

	void BandPass(float Lower, float Higher)
	{
		highPass(Lower);
		lowPass(Higher);
	}
};








class Whisper;
class spectrum {
private:
    Complex* frequencyBins;
    int paddedSize;
    int originalSize;
    int sampleRate;
    Complex Weight = Complex(1.0, 0.0);

public:

    int getPaddedSize()const { return paddedSize; }
    int getSampleRate()const { return sampleRate; }

    spectrum(Complex* frequencyBins, int size, int sampleCount, int SampleRate)
    {

        this->frequencyBins = frequencyBins;
        paddedSize = size;
        originalSize = sampleCount;
        this->sampleRate = SampleRate;
        //  ReverseBitPermutation(); //ready frequencyBins for butterfly
        fft(false);
    }

    Whisper IFFT(); //{
    //	fft(true);
    //	for (int i = 0; i < paddedSize && paddedSize != 0; i++)
    //	{
    //		frequencyBins[i].setReal(frequencyBins[i].getReal() / paddedSize);
    //		frequencyBins[i].setImaginary(frequencyBins[i].getImaginary() / paddedSize); //why
    //	}

    //	short* Samples = new short[originalSize];
    //	for (int i = 0; i < originalSize; i++)
    //	{
    //		long long temp = (long long)frequencyBins[i].getReal();
    //		if (temp > 32767)  temp = 32767;
    //		if (temp < -32768) temp = -32768;
    //		Samples[i] = (short)temp;
    //	
    //	}


    //	return Whisper(Samples, originalSize, sampleRate);
    //}

    void fft(bool inverse)
    {
        ReverseBitPermutation();
        if (inverse)
            ButterFly(true);
        else
            ButterFly(false);
    }

    int returnPower2(int size)
    {
        int base = 2;
        int power = 1;

        while (base < size)
        {
            base *= 2;
            power++;
        }

        return power;



    }
    //fuck this dumb algo
    //the poeple fucking using this for a living have no fucking clue what this algo does like holy shit


    Complex FindNextWeight(int size, bool inverse)
    {
        int sign = -1;
        if (inverse) sign *= -1;
        double Angle = sign * (2 * 3.14) / size;
        return Complex(cos(Angle), sin(Angle));
    }

    void ButterFly(bool inverse) {
        Complex Weight;

        for (int chunkSize = 2; chunkSize <= paddedSize; chunkSize *= 2) {

            Weight = FindNextWeight(chunkSize, inverse);

            for (int i = 0; i < paddedSize; i += chunkSize)
            {
                Complex curentWight(1.0, 0.0);
                for (int j = 0; j < chunkSize / 2; j++)
                {
                    Complex term1 = frequencyBins[i + j];
                    Complex term2 = frequencyBins[i + j + chunkSize / 2] * curentWight;
                    frequencyBins[i + j] = term1 + term2;
                    frequencyBins[i + j + chunkSize / 2] = term1 - term2;
                    curentWight = curentWight * Weight;
                }
            }

        }
    }



    void ReverseBitPermutation() {





        int* IndexfrequencyBins = new int[paddedSize];

        for (int i = 0; i < paddedSize; i++)
            IndexfrequencyBins[i] = -1;

        int j = 0;
        for (int i = 0; i < paddedSize; i++)
        {
            bool allreadySwapped = false;
            int indexToSwap = reverse(i, returnPower2(paddedSize));

            for (int k = 0; k < j; k++)
            {
                if (i == IndexfrequencyBins[k])
                {
                    allreadySwapped = true;
                    break;
                }
            }//if already swapped continue 

            //else swap

            if (allreadySwapped) continue;

            Complex temp = frequencyBins[indexToSwap];
            frequencyBins[indexToSwap] = frequencyBins[i];
            frequencyBins[i] = temp;


            //IndexfrequencyBins[j++] = i;
            IndexfrequencyBins[j++] = indexToSwap;


        }
        delete[] IndexfrequencyBins;
    }

    int reverse(int x, int power2) {
        int result = 0;
        for (int i = 0; i < power2; i++) {
            result = (result << 1) | (x & 1);
            x >>= 1;
        }
        return result;
    }

    void applyFilter(Filter& filt)
    {
        //filt(paddedSize / 2, sampleRate);

        int i = 0;

        for (i; i < paddedSize / 2; i++)
        {
            frequencyBins[i].setReal(frequencyBins[i].getReal() * filt.getWeight(i));
            frequencyBins[i].setImaginary(frequencyBins[i].getImaginary() * filt.getWeight(i));
        }

        int j = 0;
        for (i = paddedSize - 1; i > paddedSize / 2; i--, j++)
        {
            frequencyBins[i].setReal(frequencyBins[i].getReal() * filt.getWeight(j));
            frequencyBins[i].setImaginary(frequencyBins[i].getImaginary() * filt.getWeight(j));
        }
    }

};




/*Byte 0-3:   chunkId        → "RIFF"
Byte 4-7:   chunkSize      → int  (4 bytes)
Byte 8-11:  format         → "WAVE"
Byte 12-15: subchunk1Id    → "fmt "
Byte 16-19: subchunk1Size  → int  (4 bytes) = 16
Byte 20-21: audioFormat    → short (2 bytes) = 1 for PCM
Byte 22-23: numChannels    → short (2 bytes)
Byte 24-27: sampleRate     → int  (4 bytes)
Byte 28-31: byteRate       → int  (4 bytes)
Byte 32-33: blockAlign     → short (2 bytes)
Byte 34-35: bitsPerSample  → short (2 bytes)
Byte 36-39: subchunk2Id    → "data"
Byte 40-43: subchunk2Size  → int  (4 bytes)
Byte 44+:   actual audio samples*/


// can skip bytes 0-3 8-11 12 -15 

fstream* returnFile(char* name);

int getLength(const char* str) {

    if (!str)
        return 0;


    int i = 0;

    while (*(str + i) != '\0') {
        i++;
    }

    return i;

}


bool areEqual(char* s1, char* s2) {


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

#pragma pack(push, 1) //tells compiler to remove all padding and save current preference
struct WavHeader {
    char chunkId[4]; // "RIFF"
    int chunkSize; // Total file size - 8
    char format[4]; // "WAVE"
    char subchunk1Id[4]; // "fmt "
    int subchunk1Size; // 16 for PCM
    short audioFormat; // 1 for PCM
    short numChannels; // 1 for Mono, 2 for Stereo
    int sampleRate; // e.g. 44100
    int byteRate; // sampleRate * numChannels * 2
    short blockAlign; // numChannels * 2
    short bitsPerSample; // 16
    char subchunk2Id[4]; // "data"
    int subchunk2Size; // Size of audio data in bytes




    void ReadBytes(WavHeader& header, char* fileToOpeen)
    {
        header.chunkSize = 0;
        header.subchunk1Size = 0;
        header.audioFormat = 0;
        header.numChannels = 0;
        header.sampleRate = 0;
        header.byteRate = 0;
        header.blockAlign = 0;
        header.bitsPerSample = 0;
        header.subchunk2Size = 0;

        fstream* File = returnFile(fileToOpeen);
        char ch = '\0';

        for (int i = 0; i < 36; i++)
        {
            File->get(ch);

            if (i >= 0 && i <= 3)
                header.chunkId[i] = ch;
            else if (i >= 4 && i <= 7)
                header.chunkSize |= ((unsigned char)ch << ((i - 4) * 8));
            else if (i >= 8 && i <= 11)
                header.format[i - 8] = ch;
            else if (i >= 12 && i <= 15)
                header.subchunk1Id[i - 12] = ch;
            else if (i >= 16 && i <= 19)
                header.subchunk1Size |= ((unsigned char)ch << ((i - 16) * 8));
            else if (i >= 20 && i <= 21)
                header.audioFormat |= ((unsigned char)ch << ((i - 20) * 8));
            else if (i >= 22 && i <= 23)
                header.numChannels |= ((unsigned char)ch << ((i - 22) * 8));
            else if (i >= 24 && i <= 27)
                header.sampleRate |= ((unsigned char)ch << ((i - 24) * 8));
            else if (i >= 28 && i <= 31)
                header.byteRate |= ((unsigned char)ch << ((i - 28) * 8));
            else if (i >= 32 && i <= 33)
                header.blockAlign |= ((unsigned char)ch << ((i - 32) * 8));
            else if (i >= 34 && i <= 35)
                header.bitsPerSample |= ((unsigned char)ch << ((i - 34) * 8));
        }

        // search for data chunk
        char id[4];
        int chunkSize = 0;
        while (File->good())
        {
            File->get(id[0]);
            File->get(id[1]);
            File->get(id[2]);
            File->get(id[3]);

            unsigned char b[4];
            File->get((char&)b[0]);
            File->get((char&)b[1]);
            File->get((char&)b[2]);
            File->get((char&)b[3]);
            chunkSize = b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);

            if (id[0] == 'd' && id[1] == 'a' && id[2] == 't' && id[3] == 'a')
            {
                header.subchunk2Size = chunkSize;
                break;
            }
            // skip this chunk
            for (int i = 0; i < chunkSize; i++)
            {
                char skip;
                File->get(skip);
            }
        }

        File->close();
        delete File;
    }

    //void ReadBytes(WavHeader& header, char* fileToOpeen)
    //{
    //	fstream* File = returnFile(fileToOpeen);
    //	char ch = '\0';

    //	for (int i = 0; i < 44; i++)
    //	{

    //	
    //		header.chunkSize = 0;
    //		header.subchunk1Size = 0;
    //		header.audioFormat = 0;
    //		header.numChannels = 0;
    //		header.sampleRate = 0;
    //		header.byteRate = 0;
    //		header.blockAlign = 0;
    //		header.bitsPerSample = 0;
    //		header.subchunk2Size = 0;

    //		File->get(ch);

    //		//multiply by 8 to account for lil endian


    //		if (i >= 0 && i <= 3)
    //			header.chunkId[i] = ch;
    //		else if (i >= 4 && i <= 7)
    //			header.chunkSize |= ((unsigned char)ch << ((i - 4) * 8));
    //		else if (i >= 8 && i <= 11)
    //			header.format[i - 8] = ch;
    //		else if (i >= 12 && i <= 15)
    //			header.subchunk1Id[i - 12] = ch;
    //		else if (i >= 16 && i <= 19)
    //			header.subchunk1Size |= ((unsigned char)ch << ((i - 16) * 8));
    //		else if (i >= 20 && i <= 21)
    //			header.audioFormat |= ((unsigned char)ch << ((i - 20) * 8));
    //		else if (i >= 22 && i <= 23)
    //			header.numChannels |= ((unsigned char)ch << ((i - 22) * 8));
    //		else if (i >= 24 && i <= 27)
    //			header.sampleRate |= ((unsigned char)ch << ((i - 24) * 8));
    //		else if (i >= 28 && i <= 31)
    //			header.byteRate |= ((unsigned char)ch << ((i - 28) * 8));
    //		else if (i >= 32 && i <= 33)
    //			header.blockAlign |= ((unsigned char)ch << ((i - 32) * 8));
    //		else if (i >= 34 && i <= 35)
    //			header.bitsPerSample |= ((unsigned char)ch << ((i - 34) * 8));
    //		else if (i >= 36 && i <= 39)
    //			header.subchunk2Id[i - 36] = ch;
    //		else if (i >= 40 && i <= 43)
    //			header.subchunk2Size |= ((unsigned char)ch << ((i - 40) * 8));
    //	}

    //	cout << "subchunk2Size read: " << header.subchunk2Size << "\n";
    //	cout << "bitsPerSample read: " << header.bitsPerSample << "\n";
    //	cout << "file open: " << File->is_open() << "\n";

    //	File->close();
    //	delete File;
    //}

    void setVars(const char* fileToOpeen)
    {
        ReadBytes(*this, (char*)fileToOpeen);
    }

    WavHeader() {



        subchunk2Id[0] = 'd';
        subchunk2Id[1] = 'a';
        subchunk2Id[2] = 't';
        subchunk2Id[3] = 'a';

        subchunk1Size = 16;
        audioFormat = 1;
        numChannels = 1;
        chunkSize = 0;
        sampleRate = 0;
        byteRate = 0;
        blockAlign = 0;
        bitsPerSample = 16;   // default to 16 since you convert 8-bit to 16-bit
        subchunk2Size = 0;


        chunkId[0] = 'R';
        chunkId[1] = 'I';
        chunkId[2] = 'F';
        chunkId[3] = 'F';


        format[0] = 'W';
        format[1] = 'A';
        format[2] = 'V';
        format[3] = 'E';


        subchunk1Id[0] = 'f';
        subchunk1Id[1] = 'm';
        subchunk1Id[2] = 't';
        subchunk1Id[3] = ' ';


    }




};
#pragma pack(pop)//tells compiler to forget current prefernce




fstream* returnFile(char* name) {
    fstream* File = new fstream;
    if (areEqual(name, (char*)"sample"))
        File->open("sample.wav", ios::binary | ios::in | ios::out);
    else if (areEqual(name, (char*)"sample2"))
        File->open("sample2.wav", ios::binary | ios::in | ios::out);
    else if (areEqual(name, (char*)"sample3"))
        File->open("sample3.wav", ios::binary | ios::in | ios::out);
    else if (areEqual(name, (char*)"sample4"))
        File->open("sample4.wav", ios::binary | ios::in | ios::out);

    //cout << File->is_open();

    return File;


}






class spectrum;


class Whisper {
private:
    WavHeader header;
    short* samples;
    int sampleCount;

public:


    Whisper() {
        samples = nullptr;
        sampleCount = 0;
    }

    Whisper(short* Samples, int sampleCount, int SampleRate) {
        samples = Samples;
        this->sampleCount = sampleCount;
        header.numChannels = 1;
        header.sampleRate = SampleRate;
        header.subchunk2Size = sampleCount * 2;
        header.chunkSize = 36 + sampleCount * 2;
        header.byteRate = SampleRate * header.numChannels * 2;
        header.blockAlign = header.numChannels * 2;
        header.bitsPerSample = 16;
    }

    int getSampleCount() { return sampleCount; }

    void ReadSamples(char* fileToOpen)
    {
        fstream* File = returnFile(fileToOpen);
        char ch = '\0';

        // skip first 36 bytes
        for (int i = 0; i < 36; i++)
            File->get(ch);

        // search for data chunk
        char id[4];
        int chunkSize = 0;
        while (File->good())
        {
            File->get(id[0]);
            File->get(id[1]);
            File->get(id[2]);
            File->get(id[3]);

            unsigned char b0, b1, b2, b3;
            File->get((char&)b0); File->get((char&)b1);
            File->get((char&)b2); File->get((char&)b3);
            chunkSize = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);

            if (id[0] == 'd' && id[1] == 'a' && id[2] == 't' && id[3] == 'a')
                break;

            for (int i = 0; i < chunkSize; i++)
            {
                char skip;
                File->get(skip);
            }
        }

        // now read samples
        if (header.bitsPerSample == 16)
        {
            for (int i = 0; i < sampleCount; i++)
            {
                short sample = 0;
                File->get(ch); sample |= ((unsigned char)ch << 0);
                File->get(ch); sample |= ((unsigned char)ch << 8);
                samples[i] = sample;
            }
        }
        else
        {
            for (int i = 0; i < sampleCount; i++)
            {
                File->get(ch);
                samples[i] = ((unsigned char)ch - 128) * 256;
            }
            header.bitsPerSample = 16;
            header.byteRate = header.sampleRate * header.numChannels * 2;
            header.blockAlign = header.numChannels * 2;
            header.subchunk2Size = sampleCount * 2;
        }

        File->close();
        delete File;
    }

    //void ReadSamples(char* fileToOpen)
    //{
    //	fstream* File = returnFile(fileToOpen);
    //	char ch = '\0';

    //	// skip first 44 bytes (header)
    //	for (int i = 0; i < 44; i++)
    //		File->get(ch);





    //	if (header.bitsPerSample == 16)
    //	{
    //		for (int i = 0; i < sampleCount; i++)
    //		{
    //			short sample = 0;
    //			File->get(ch); sample |= ((unsigned char)ch << 0); //read 2 bytes
    //			File->get(ch); sample |= ((unsigned char)ch << 8);
    //			samples[i] = sample;
    //		}
    //	}
    //	else // 8 bit, convert to 16
    //	{
    //		for (int i = 0; i < sampleCount; i++)
    //		{
    //			File->get(ch);
    //			samples[i] = ((unsigned char)ch - 128) * 256; //-128 since 128= 0 in 8 bit then * 256 to get 16 bit
    //		}
    //		// update header to reflect conversion
    //		header.bitsPerSample = 16;
    //		header.byteRate = header.sampleRate * header.numChannels * 2;
    //		header.blockAlign = header.numChannels * 2;
    //		header.subchunk2Size = sampleCount * 2;
    //	}

    //	File->close();
    //	delete File;
    //}
    Whisper(const char* filename) {

        // calculate sample count

        header.setVars(filename);

        if (header.chunkId[0] != 'R' || header.chunkId[1] != 'I' || header.chunkId[2] != 'F' || header.chunkId[3] != 'F')
        {
            //cout << "Unsupported format\n";
            sampleCount = 0;
            samples = nullptr;
            return;
        }

        if (header.bitsPerSample == 16)
            sampleCount = header.subchunk2Size / 2;
        else
            sampleCount = header.subchunk2Size;

        samples = new short[sampleCount];

        ReadSamples((char*)filename);
    };

    Whisper(const Whisper& other) {

        this->samples = nullptr;
        this->sampleCount = other.sampleCount;
        this->header = other.header; //make header copy constructor 
        this->samples = new short[this->sampleCount];
        for (int i = 0; i < sampleCount; i++)
            this->samples[i] = other.samples[i];
    }

    ~Whisper() {
        delete[] samples;
    }


    // Phase 2 operations

    short FindMax(int& iterator) {

        short max = samples[0];

        for (int i = 0; i < sampleCount; i++)
        {
            int temp = samples[i];
            if (temp < 0) temp = -temp;
            if (temp > max) { max = samples[i]; iterator = i; };
        }
        return max;
    }

    void scale(float factor)
    {
        long long int temp = 0; //long long to acount for very large values in gain
        for (int i = 0; i < sampleCount; i++) {


            temp = samples[i] * factor;
            if (temp > 32767)
            {
                temp = 32767;
            }
            else if (temp < -32768)
            {
                temp = -32768;
            }

            samples[i] = temp;
        }
    }

    void normalize() {

        int max, iterator;
        max = FindMax(iterator);
        if (max == 0) return;
        float factor = 32767.0 / max;

        scale(factor);

    }

    void operator*=(float gain) {

        scale(gain);
    }

    void reverse()
    {
        short* reverse = new short[sampleCount];
        int j = 0;
        for (int i = sampleCount - 1; i > -1; i--)
            reverse[j++] = samples[i];

        delete[] samples;
        samples = reverse;
        reverse = nullptr;

    }

    Whisper splice(float startTime, float endTime)
    {
        int startIndex = startTime * header.sampleRate;
        int endIndex = endTime * header.sampleRate;

        int newSampleCount = endIndex - startIndex;
        if (startIndex<0 || endIndex>sampleCount) return *this; //invalid input


        short* newSamples = new short[newSampleCount];

        int j = 0;
        for (int i = startIndex; i < endIndex; i++)
        {
            newSamples[j++] = samples[i];
        }

        Whisper newWhisper = *this;

        newWhisper.sampleCount = newSampleCount;
        delete[] newWhisper.samples;
        newWhisper.samples = newSamples;
        newWhisper.header.subchunk2Size = newSampleCount * 2;
        newWhisper.header.chunkSize = 36 + newSampleCount * 2;

        return newWhisper;

    }
    Whisper operator+(const Whisper& other) const {

        bool isLarger = true;
        if (sampleCount < other.sampleCount) isLarger = false;

        int newSampleCount = 0;
        if (isLarger)
        {
            newSampleCount = this->sampleCount;
        }
        else
            newSampleCount = other.sampleCount;


        short* newSamples = new short[newSampleCount];

        for (int i = 0; i < sampleCount; i++)
        {
            if (isLarger)
            {
                newSamples[i] = samples[i];
            }
            else
                newSamples[i] = other.samples[i];

        }

        if (isLarger)
        {
            for (int i = 0; i < other.sampleCount; i++)
            {
                long long temp = samples[i] + other.samples[i];

                if (temp > 32767)
                    temp = 32767;
                else if (temp < -32768)
                    temp = -32768;

                newSamples[i] = temp;

            }
        }
        else
            for (int i = 0; i < sampleCount; i++)
            {
                long long temp = samples[i] + other.samples[i];

                if (temp > 32767)
                    temp = 32767;
                else if (temp < -32768)
                    temp = -32768;

                newSamples[i] = temp;
            }

        Whisper newWhisper = *this;
        newWhisper.sampleCount = newSampleCount;
        delete[] newWhisper.samples;
        newWhisper.samples = newSamples;

        return newWhisper;

    }
    void operator+=(const Whisper& other) {

        int newSampleCount = this->sampleCount + other.sampleCount;
        short* newSamples = new short[newSampleCount];

        int i = 0;
        for (i; i < sampleCount; i++)
        {
            newSamples[i] = samples[i];
        }

        for (int j = 0; j < other.sampleCount && i < newSampleCount; i++, j++)
        {
            newSamples[i] = other.samples[j];
        }

        delete[] samples;
        samples = newSamples;
        this->sampleCount = newSampleCount;

    }




    int returnPower2(int size)
    {
        int base = 2;
        int power = 1;

        while (base < size)
        {
            base *= 2;
            power++;
        }

        return base;



    }

    Complex* padArr(int& size)
    {

        int NewSampleCount = returnPower2(sampleCount);
        Complex* paddedArr = new Complex[NewSampleCount];

        int i = 0;
        for (i = 0; i < sampleCount; i++)
        {
            paddedArr[i].setReal(samples[i]);
        }

        for (i; i < NewSampleCount; i++)
        {
            paddedArr[i] = 0;
        }


        size = NewSampleCount;
        return paddedArr;

    }


    spectrum SPEC();
    /*{
        int size = 0;
        Complex* Arr = padArr(size);
        return spectrum(Arr, size, sampleCount, header.sampleRate);

    }*/



    void save() {



        ofstream outFile("audio.wav", ios::binary | ios::trunc);

        if (!outFile.is_open()) {
            cout << "Error: Could not open audio.wav for writing!\n";
            return;
        }

        //write header
        header.subchunk2Size = sampleCount * 2;
        header.chunkSize = 36 + sampleCount * 2;
        outFile.write((char*)&header, sizeof(WavHeader));

        //   samples
        outFile.write((char*)samples, sampleCount * sizeof(short));

        outFile.close();
        cout << "Success! Audio exported to audio.wav\n";
    }

};



class Orchestrator {
private:
    Whisper* whispers[4];
    spectrum* spectrums[4];
    int activeWhisper;
    int activeSpectrum;
public:

    Orchestrator() {
        for (int i = 0; i < 4; i++)
        {
            whispers[i] = nullptr;
            spectrums[i] = nullptr;
        }
        activeSpectrum = activeWhisper = 0;
    }

    ~Orchestrator()
    {
        for (int i = 0; i < 4; i++)
        {
            if (whispers[i] != nullptr) delete whispers[i];
            if (spectrums[i] != nullptr) delete spectrums[i];
        }
    }

    void SetActiveSlot(int choice, bool Whisper) {
        if (choice < 0 || choice>3)
        {
            cout << "Invalid Seltection\n ";
            return;
        }

        if (Whisper) activeWhisper = choice;
        else activeSpectrum = choice;

    }

    void LoadWhisper(int choice, char* name) {
        if (choice < 0 || choice >3)
        {
            cout << "Invalid Selection!!!" << endl;
            return;
        }

        if (whispers[choice] != nullptr)
            delete whispers[choice];

        Whisper* temp = new Whisper(name);
        if (temp->getSampleCount() == 0)
        {
            cout << "Failed to load file... unsupported format\n";
            delete temp;
            return;
        }
        whispers[choice] = temp;
        activeWhisper = choice;
        //cout << "sampleCount: " << whispers[choice]->getSampleCount() << "\n";
        cout << "loaded Whisper and set active Whisper Slot " << choice;
    }

    void TimeDomain()
    {
        if (whispers[activeWhisper] == nullptr)
        {
            cout << "No Whisper Loaded\n ";
            return;
        }

        int selection = -1;
        cout << "Which Operation do you want to preform\n"
            << "1:\t Normalize\n"
            << "2:\t Gain\n"
            << "3:\t Reverse\n"
            << "4:\t Splice\n"
            << "5:\tMix\n"
            << "6:\t Concatenate\n";
        cin >> selection;

        switch (selection)
        {
        default:
        {
            cout << "Invalid Selection\n";
            break;
        }

        case 1:
        {
            whispers[activeWhisper]->normalize();
            cout << "normailzed\n";
            break;
        }

        case 2:
        {
            /*void operator*=(float gain) {

                    scale(gain);
                }*/
            float gain;
            cout << "Enter Gain Factor";
            cin >> gain;
            *(whispers[activeWhisper]) *= gain;
            cout << "Gain Applied\n";
            break;
        }

        case 3:
        {
            whispers[activeWhisper]->reverse();
            cout << "Reversed\n";
            break;
        }
        case 4:
        {
            //splice(float startTime, float endTime)
            float startTime, endTime;
            cout << "Enter start and end splice Times";
            cin >> startTime >> endTime;
            Whisper temp = whispers[activeWhisper]->splice(startTime, endTime);
            if (whispers[activeWhisper] != nullptr) delete whispers[activeWhisper];
            whispers[activeWhisper] = new Whisper(temp);
            cout << "Splice preformed\n";
            break;
        }
        case 5:
        {
            int selection;
            cout << "Enter selection to mix with (0-4): ";
            cin >> selection;

            if (selection < 0 || selection > 3)
            {
                cout << "Invalid Selection";
                return;
            }

            if (whispers[selection] == nullptr)
            {
                cout << "selected Slot is empty\n";
                return;
            }

            Whisper temp = *whispers[activeWhisper] + *whispers[selection];
            delete whispers[activeWhisper];
            whispers[activeWhisper] = new Whisper(temp);
            cout << "Mixed\n";
            break;
        }
        case 6:
        {
            int selection;
            cout << "Enter selection to concatoante (0-4): ";
            cin >> selection;

            if (selection < 0 || selection > 3)
            {
                cout << "Invalid Selection";
                return;
            }

            if (whispers[selection] == nullptr)
            {
                cout << "selected Slot is empty\n";
                return;
            }

            *whispers[activeWhisper] += *whispers[selection];
            cout << "Concatenated\n";
            break;
        }

        }
        return;
    }

    void FrequencyDomain()
    {
        if (whispers[activeWhisper] == nullptr && spectrums[activeSpectrum] == nullptr)
        {
            cout << "No Whisper or Spectrum Loaded\n ";
            return;
        }

        int selection = -1;
        cout << "Which Operation do you want to preform\n"
            << "1:\t FFT\n"
            << "2:\t Low Pass\n"
            << "3:\t High Pass\n"
            << "4:\t Band pass\n"
            << "5:\tIfft\n";
        //<< "6:\t Concatenate\n";
        cin >> selection;




        switch (selection)
        {
        default:
        {
            cout << "Invalid Selection\n";
            break;
        }

        case 1:
        {
            if (spectrums[activeWhisper] != nullptr) delete spectrums[activeWhisper];

            spectrums[activeWhisper] = new spectrum(whispers[activeWhisper]->SPEC());
            activeSpectrum = activeWhisper;
            cout << "FFT done (changed active spectrum to " << activeSpectrum << " )\n";
            break;
        }

        case 2:
        {
            float cutoff;
            cout << "Enter cutoff frequency: ";
            cin >> cutoff;

            Filter filt(spectrums[activeSpectrum]->getPaddedSize() / 2, spectrums[activeSpectrum]->getSampleRate());
            filt.lowPass(cutoff);
            spectrums[activeSpectrum]->applyFilter(filt);
            cout << "Low pass applied\n";
            break;
        }

        case 3:
        {
            float cutoff;
            cout << "Enter cutoff frequency: ";
            cin >> cutoff;

            Filter filt(spectrums[activeSpectrum]->getPaddedSize() / 2, spectrums[activeSpectrum]->getSampleRate());
            filt.highPass(cutoff);
            spectrums[activeSpectrum]->applyFilter(filt);
            cout << "High pass applied\n";
            break;
        }
        case 4:
        {
            float low, high;
            cout << "enter Lower and than upper frequency";
            cin >> low >> high;

            Filter filt(spectrums[activeSpectrum]->getPaddedSize() / 2, spectrums[activeSpectrum]->getSampleRate());
            filt.BandPass(low, high);
            spectrums[activeSpectrum]->applyFilter(filt);
            cout << "Band pass applied\n";
            break;
        }
        case 5:
        {
            Whisper result = spectrums[activeSpectrum]->IFFT();
            delete whispers[activeWhisper];
            whispers[activeWhisper] = new Whisper(result);
            cout << "IFFT done result stored in " << activeWhisper << "\n";
            break;
        }


        }
        return;
    }


    void Run()
    {
        int choice = 0;
        while (true) {
            cout << "\n==========================================\n"
                << "        Weclome To The Master of Whisperers\n"
                << "==========================================\n"
                << "1:\t Load WAV file\n"
                << "2:\t Set active slot\n"
                << "3:\t Time Domain\n"
                << "4:\t Frequency Domain\n"
                << "5:\t Save active slot to audio.wav\n"
                << "6:\t Exit\n";
            cin >> choice;

            switch (choice)
            {
            default:
            {
                cout << "Invalid Selection \n";
                break;
            }

            case 1:
            {
                int slot;
                char filename[50];

                cout << "Enter slot (0-4) ";
                cin >> slot;
                cout << "Enter filename (sample/sample2/sample3/sample4): ";
                cin >> filename;

                LoadWhisper(slot, filename);
                break;
            }

            case 2:
            {
                int slot;
                cout << "Enter active slot 0-3: ";
                cin >> slot;

                if (whispers[slot] != nullptr)
                {
                    activeWhisper = slot;
                    cout << "Active slot set to " << slot << "\n";
                }
                else cout << "Slot empty\n";

                break;

            }

            case 3:
            {
                TimeDomain();
                break;
            }

            case 4:
            {
                FrequencyDomain();
                break;
            }
            case 5:
            {
                if (activeWhisper == -1 || whispers[activeWhisper] == nullptr) {
                    cout << "No active whisper to save!\n";
                }
                else {
                    whispers[activeWhisper]->save();
                }

                break;
            }
            case 6:
            {
                exit(0);
            }
            }//switch
        }//while(true)
    }//func
};
