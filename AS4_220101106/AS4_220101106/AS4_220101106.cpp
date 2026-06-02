// Assignment_4.cpp : Defines the entry point for the console application.
//

// This program is generating the reference data and for testing another project is provieded names "testing_of_assigment-4"
#include "StdAfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
double abss(double val)
{
	if (val < 0.0)
	{
		return -1 * val;
	}
	return val;
}
// Define framesize N and P
const int N = 320;
const int P = 12;
#define M_PI 3.14159265358979323846

// Function to calculate the raised sine window
void sinewindow(double *capstralcoeffi, int P)
{
	for (int i = 1; i <= P; i++)
	{
		double temp = 1 + (P / 2.0) * sin((M_PI * i) / P);
		capstralcoeffi[i] *= temp;
	}
}

// Function to calculate the capstral coefficients
// This function will store the data in file and also returns the data in form of array to find the average of the data
double *capstralcoefficients(double *ai, double E0, FILE *file)
{
	// Array to store the capstral values
	double *data = (double *)malloc((P + 1) * sizeof(double));

	if (!data)
	{
		printf("Memory allocation failed in capstral function");
		return NULL;
	}

	// First cepstral coefficient is log of energy
	data[0] = log(E0);

	// find rest of the cepstral coefficients
	for (int n = 1; n <= P; n++)
	{
		data[n] = ai[n - 1];

		for (int k = 1; k < n; k++)
		{
			data[n] += (k / (double)n) * data[k] * ai[n - k - 1];
		}
	}

	// Apply sine window to the capstral coefficients that are calculated
	sinewindow(data, P);

	// print the output in file
	for (int n = 1; n <= P; n++)
	{
		fprintf(file, "%lf ", data[n]);
	}
	fprintf(file, "\n");

	// Return double array containing the capstral values
	return data;
}

// Fucntion to read data from the file and store it into one array of double
// This fucntion will also store the maximum element(abssolute vlaue) and index of it
// Also find the sum of all the data of the file to find the DC shift
// Also returns the number of entries in the file
double *loaddata(const char *file, int *valuecount, double *max, int *index, double *sum)
{
	FILE *file1 = fopen(file, "r");
	if (!file1)
	{
		printf("Error while opening file in loaddata function");
		return NULL;
	}

	double temp;
	*valuecount = 0;

	// Finding the number of values in file
	while (fscanf(file1, "%lf", &temp) != EOF)
	{

		// Finding sum
		*sum = *sum + temp;

		// Update maximum if new greater value is found
		if (abss(temp) > *max)
		{
			*max = abss(temp);
			*index = *valuecount;
		}
		(*valuecount)++;
	}
	// Reset file pointer
	rewind(file1);

	// Allocate memory to store the file data
	double *data = (double *)malloc((*valuecount) * sizeof(double));
	if (!data)
	{
		printf("Memory allocation failed");
		fclose(file1);
		return NULL;
	}

	// Storing the file data in "data" and this will be returned at the end
	for (int i = 0; i < *valuecount; i++)
	{
		fscanf(file1, "%lf", &data[i]);
	}

	// Closing the input file
	fclose(file1);
	return data;
}

// Function of find all the Ri's from o to p
// Here k indicates the shift
double calculateRi(double *input, int k)
{
	double sum = 0;
	for (int i = 0; i < N - k; i++)
	{
		sum += input[i] * input[i + k];
	}
	return sum;
}

double *calculateAi(double R[], double E[])
{

	// Array to store the alpha values
	double alpha[P + 1][P + 1] = {0};

	// Applying levnson derbins algortithm
	for (int i = 1; i <= P; i++)
	{
		double sum = 0;
		for (int j = 1; j < i; j++)
		{
			sum += R[i - j] * alpha[i - 1][j];
		}

		double k = (R[i] - sum) / E[i - 1];
		alpha[i][i] = k;

		for (int j = 1; j < i; j++)
		{
			alpha[i][j] = alpha[i - 1][j] - (k * alpha[i - 1][i - j]);
		}

		E[i] = (1 - k * k) * E[i - 1];
	}

	double *data = (double *)malloc((P) * sizeof(double));

	// printf("Ai_values of the frame\n");
	for (int i = 1; i <= P; i++)
	{
		data[i - 1] = alpha[P][i];
		// printf("%lf ", data[i-1]);
	}
	// printf("\n");

	// Return double array containing the ci values
	return data;
}

// Fucntion to print the array with size "size"
void printArray(double *arr, int size)
{
	for (int i = 0; i < size; i++)
	{
		printf("%lf ", arr[i]);
	}
	printf("\n");
}

// function to apply hamming window
void hammingwindow(double *data, int framesize)
{
	for (int i = 0; i < framesize; i++)
	{
		// Hamming window formula
		double temp = 0.54 - 0.46 * cos((2 * M_PI * i) / (framesize - 1));

		// Apply the Hamming window
		data[i] *= temp;
	}
}

// Function to calculate the average of ci values, file containing 100 rows and 13 cols is passed to the fucntion, it is the ci vlaues of 20 files(each file having 5 frames so 20*5=100 rows)
void findaverage(double arr[100][13], FILE *outputfile)
{

	// For each frame run one loop
	for (int k = 0; k < 5; k++)
	{

		// Array to store average value
		double nums[13] = {0};

		// For each frame(row) from every file and add all the cepstral values
		// e.g First row of each file is read and then find the average for first file cepstral values
		for (int i = k; i < 100; i += 5)
		{
			for (int j = 1; j <= 12; j++)
			{
				nums[j] += arr[i][j];
			}
		}

		// Write the average of all ci values in the file
		for (int i = 1; i <= 12; i++)
		{
			nums[i] = nums[i] / 20;
			fprintf(outputfile, "%lf ", nums[i]);
		}
		fprintf(outputfile, "\n");
	}
}

int main(int argc, char *argv[])
{

	int rowcount = 0;

	// Array to store the ci values
	double arr[100][13];

	// Loop for each 20 files because each vowel is have 20 reference files
	// Need to change varible name in the file to run this code for different vowel
	for (int filenum = 1; filenum <= 30; filenum++)
	{

		// Dynamically generate input file name
		char inputfile[50];
		sprintf(inputfile, "220101106_u_%d.txt", filenum);

		// Dyanmically generate output file name(there is only one ouput file for one vowel)
		char outputfile[50];
		sprintf(outputfile, "220101106_u_ci.txt");

		int count = 0;
		double max = 0;
		int index = 0;
		double sum = 0;

		// Loading data form the file
		double *file1 = loaddata(inputfile, &count, &max, &index, &sum);

		// Find normalization factor
		double normalization = 5000 / max;

		// Finding average value of file data to find the Dc shift
		sum = sum / count;

		// Applying DC shift and noramlization
		for (int i = 0; i < count; i++)
		{
			file1[i] = (file1[i] - sum) * normalization;
		}

		// We are taking 5 frames at maximum value
		// I have taken 2 frames previous to current frame and 2 frames next to maximum index
		// 2 frames = 2*320 = 640 and 160 samples of maximum frame so 640+160 = 800
		// We will take 800 sample before maximum index and 800 after that
		int temp = index - 800;

		// Arrays for calculateRi and error values
		double nums[N];
		double R[P + 1];
		double E[P + 1];

		// Apply hamming window to the data
		// hammingwindow(nums, N);

		// Now take 320 samples starting from temp and execute the code and do it for 5 times
		for (int frame = 0; frame < 5; frame++)
		{

			// Finding starting and ending position of frame
			int start = temp + frame * N;
			int end = start + N;

			// Check for out of bound condition
			if (start >= 0 && end <= count)
			{

				// Load one frame data in nums
				for (int i = 0; i < N; i++)
				{
					nums[i] = file1[start + i];
				}

				// Calculate R_0 to R_P for the current frame
				for (int i = 0; i <= P; i++)
				{
					R[i] = calculateRi(nums, i);
				}

				// part of the levnson derbins
				E[0] = R[0];

				// Calculate the ai vlaues
				double *aiArray = calculateAi(R, E);

				// Open file to store the cepstral coefficients
				FILE *file1 = fopen(outputfile, "a");

				// calculting cepstral coefficients
				double *cepstralvalue = capstralcoefficients(aiArray, E[0], file1);

				// store this capstral co-efficients to the array to easily calculate the average ci values
				for (int i = 1; i <= 12; i++)
				{
					arr[rowcount][i] = cepstralvalue[i];
				}
				rowcount++;

				printf("\n");
				fclose(file1);
			}
			else
			{
				printf("Frame %d is out of bounds. Skipping.\n");
			}
		}
		free(file1);
	}

	// Open the file and store the average ci values
	FILE *out = fopen("220101106_avg_a_ci.txt", "a");
	findaverage(arr, out);
	fclose(out);
	return 0;
}
