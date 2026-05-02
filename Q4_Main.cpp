//#include"Whisper.h"
//#include"Spectrum.h"
//#include"Run.h"
#include"Q4_Submission.h"

using namespace std;

spectrum Whisper:: SPEC()
{
	int size = 0;
	Complex* Arr = padArr(size);
	return spectrum(Arr, size, sampleCount, header.sampleRate);

}


Whisper spectrum::IFFT() {
	fft(true);
	for (int i = 0; i < paddedSize && paddedSize != 0; i++)
	{
		frequencyBins[i].setReal(frequencyBins[i].getReal() / paddedSize);
		frequencyBins[i].setImaginary(frequencyBins[i].getImaginary() / paddedSize); //why
	}

	short* Samples = new short[originalSize];
	for (int i = 0; i < originalSize; i++)
	{
		long long temp = (long long)frequencyBins[i].getReal();
		if (temp > 32767)  temp = 32767;
		if (temp < -32768) temp = -32768;
		Samples[i] = (short)temp;

	}


	return Whisper(Samples, originalSize, sampleRate);
}

int main()
{
	Orchestrator o;
	o.Run();
}