
#include "stdafx.h"
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
typedef long long int ll;

#define FRAME 300

#define ENERGY_LMIT 300000000
#define ZCR_LIMIT 60

//Input form the mic will be stored in wavein
short int waveIn[16025 * 3];

//fucntions to record the voice from the microphone and play it
void PlayRecord();
void StartRecord();
#pragma comment(lib, "winmm.lib")

//Function to calculate energy and zcr
void calculateEnergyAndZCR(short int*  data, ll no_of_frames, ll* energy_of_frames, ll* zcr_of_frames);

int _tmain(int argc, _TCHAR* argv[]) {
	//Start recording for 3 second sound
	StartRecord();

    ll AvgEnergy = 0, AvgZcr = 0;
    ll Framecount;

	//Allocating memory for Enery array and ZCR array
    Framecount = (16025 * 3) / FRAME;
    ll* Energy = (ll*)calloc(Framecount, sizeof(ll));
    ll* Zcr = (ll*)calloc(Framecount, sizeof(ll));

    if (!Energy || !Zcr) {
        printf("Memory allocation failed\n");
        return -1;
    }

	//Calculate energy and zcr
    calculateEnergyAndZCR(waveIn, Framecount, Energy, Zcr);

	//Calculating Average Energy and Average ZCR
    for (ll i = 0; i < Framecount; i++) {
        AvgEnergy += Energy[i];
        AvgZcr += Zcr[i];
    }
    AvgEnergy /= Framecount;
    AvgZcr /= Framecount;
    printf("Average Energy for voice is = %lld\n, ZCR = %lld\n", AvgEnergy, AvgZcr);

	
    if(AvgEnergy > ENERGY_LMIT && AvgZcr >= ZCR_LIMIT) {
        printf("sound is YES\n");
    }
	else{
        printf("sound is NO\n");
    } 
	getchar();

	//Free up the array for energy and ZCR
	if (Energy) free(Energy);
    if (Zcr) free(Zcr);
    return 0;
}


// Function to calculate energy and ZCR for a given data set
void calculateEnergyAndZCR(short int* data, ll no_of_frames, ll* energy_of_frames, ll* zcr_of_frames) {

	//For energy we are just doing squares of the data and addining them%

    for (ll i = 0; i < no_of_frames; i++) {
        ll zcr = 0;
        for (ll j = 0; j < FRAME; j++) {
            ll index = i * FRAME + j;
            energy_of_frames[i] += data[index] * data[index];
            if (index > 0 && ((data[index-1] >= 0 && data[index] < 0) || (data[index-1] < 0 && data[index] >= 0))) {
                zcr++;
            }
        }
        zcr_of_frames[i] = zcr;
    }
}

void StartRecord()
{
    const int NUMPTS = 16025 * 3; // 3 seconds
    int sampleRate = 16025;
    // 'short int' is a 16-bit type; I request 16-bit samples below
    // for 8-bit capture, you'd use 'unsigned char' or 'BYTE' 8-bit     types
    HWAVEIN hWaveIn;
    MMRESULT result;
    WAVEFORMATEX pFormat;
    pFormat.wFormatTag = WAVE_FORMAT_PCM;     // simple, uncompressed format
    pFormat.nChannels = 1;                    //  1=mono, 2=stereo
    pFormat.nSamplesPerSec = sampleRate;      // 8.0 kHz, 11.025 kHz, 22.05 kHz, and 44.1 kHz
    pFormat.nAvgBytesPerSec = sampleRate * 2; // =  nSamplesPerSec � nBlockAlign
    pFormat.nBlockAlign = 2;                  // = (nChannels � wBitsPerSample) / 8
    pFormat.wBitsPerSample = 16;              //  16 for high quality, 8 for telephone-grade
    pFormat.cbSize = 0;
    // Specify recording parameters
    result = waveInOpen(&hWaveIn, WAVE_MAPPER, &pFormat, 0L, 0L, WAVE_FORMAT_DIRECT);
    WAVEHDR WaveInHdr;
    // Set up and prepare header for input
    WaveInHdr.lpData = (LPSTR)waveIn;
    WaveInHdr.dwBufferLength = NUMPTS * 2;
    WaveInHdr.dwBytesRecorded = 0;
    WaveInHdr.dwUser = 0L;
    WaveInHdr.dwFlags = 0L;
    WaveInHdr.dwLoops = 0L;
    waveInPrepareHeader(hWaveIn, &WaveInHdr, sizeof(WAVEHDR));
    // Insert a wave input buffer
    result = waveInAddBuffer(hWaveIn, &WaveInHdr, sizeof(WAVEHDR));
    // Commence sampling input
    result = waveInStart(hWaveIn);
	printf("recording for 3 seconds...\n");
    Sleep(3 * 1000);
    // Wait until finished recording
    waveInClose(hWaveIn);
    PlayRecord();
}
void PlayRecord()
{
    const int NUMPTS = 16025 * 3; // 3 seconds
    int sampleRate = 16025;
    // 'short int' is a 16-bit type; I request 16-bit samples below
    // for 8-bit capture, you'd    use 'unsigned char' or 'BYTE' 8-bit types
    HWAVEIN hWaveIn;
    WAVEFORMATEX pFormat;
    pFormat.wFormatTag = WAVE_FORMAT_PCM;     // simple, uncompressed format
    pFormat.nChannels = 1;                    //  1=mono, 2=stereo
    pFormat.nSamplesPerSec = sampleRate;      // 44100
    pFormat.nAvgBytesPerSec = sampleRate * 2; // = nSamplesPerSec * n.Channels * wBitsPerSample/8
    pFormat.nBlockAlign = 2;                  // = n.Channels * wBitsPerSample/8
    pFormat.wBitsPerSample = 16;              //  16 for high quality, 8 for telephone-grade
    pFormat.cbSize = 0;
    // Specify recording parameters
    waveInOpen(&hWaveIn, WAVE_MAPPER, &pFormat, 0L, 0L, WAVE_FORMAT_DIRECT);
    WAVEHDR WaveInHdr;
    // Set up and prepare header for input
    WaveInHdr.lpData = (LPSTR)waveIn;
    WaveInHdr.dwBufferLength = NUMPTS * 2;
    WaveInHdr.dwBytesRecorded = 0;
    WaveInHdr.dwUser = 0L;
    WaveInHdr.dwFlags = 0L;
    WaveInHdr.dwLoops = 0L;
    waveInPrepareHeader(hWaveIn, &WaveInHdr, sizeof(WAVEHDR));
    HWAVEOUT hWaveOut;
    printf("Playing \n");
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &pFormat, 0, 0, WAVE_FORMAT_DIRECT);
    waveOutWrite(hWaveOut, &WaveInHdr, sizeof(WaveInHdr)); // Playing the data
    Sleep(3 * 1000);                                       // Sleep for as long as there was recorded
    waveInClose(hWaveIn);
    waveOutClose(hWaveOut);
}
