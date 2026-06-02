// Assignment_3.cpp : Defines the entry point for the console application.
//
#include "StdAfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>

// Define framesize N and P
const int N = 320;
const int P = 12;

// Fucntion to read data from the file and store it into one array of double
// This fucntion will also store the maximum element(absolute vlaue) and index of it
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
        if (abs(temp) > *max)
        {
            *max = abs(temp);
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
double find_Ri(double *input, int k)
{
    double sum = 0;
    for (int i = 0; i < N - k; i++)
    {
        sum += input[i] * input[i + k];
    }
    return sum;
}

void Calculate_Ai(double R[], double E[], FILE *file)
{
    // Initialize the alpha array
    double alpha[P + 1][P + 1] = {0};

    // Applying levnson derbins algortiyh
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
        // printf("%f ", alpha[P][i]);
    }

    // Store the all alpha in file for one frame
    // Note that file is opened in append mode to add other frames data
    for (int j = 1; j <= P; j++)
    {
        fprintf(file, "%lf ", alpha[P][j]);
    }
    fprintf(file, "\n");
}

// Fucntion to print the array
void printArray(double *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%lf ", arr[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[])
{

    // For every vowal we have recorded 20 samples to generate output this loop will run for 20 times
    for (int filenum = 1; filenum <= 35; filenum++)
    {

        // Dynamically generate input file name
        char inputfile[50];
        sprintf(inputfile, "220101106_o_%d.txt", filenum);

        // Dyanmically generate output file name
        char outputfile[50];
        sprintf(outputfile, "220101106_o_%d_ai.txt", filenum);

        int count = 0;
        double maxi = 0;
        int index = 0;
        double sum = 0;

        // Loading data form the file
        double *file1 = loaddata(inputfile, &count, &max, &index, &sum);

        // Find normalization factor
		int amp=5000;
		for(int i=0;i<320;i++){
			inputfile[i]=inputfile[i]/max*amp;
		}
        // We are taking 5 frames at maximum value
        // I have taken 2 frames previous to current frame and 2 frames next to maximum index
        // 2 frames = 2*320 = 640 and 160 samples of maximum frame so 640+160 = 800
        // We will take 800 sample before maximum index and 800 after that
        int temp = index - 800;

        // Arrays for find_Ri and error values
        double nums[N];
        double R[P + 1];
        double E[P + 1];

        // Now take 320 samples starting from temp and execute the code and do it for 5 times
        for (int frame = 0; frame < 5; frame++)
        {

            // Finding starting and ending position of frame
            int start = temp + frame * N;
            int end = start + N;

            // Check for out of bound condition
            if (start >= 0 && end <= count)
            {
                for (int i = 0; i < N; i++)
                {
                    nums[i] = file1[start + i];
                }

                // Calculate R_0 to R_P for the current frame
                for (int i = 0; i <= P; i++)
                {
                    R[i] = find_Ri(nums, i);
                }

                E[0] = R[0];

                // Print R values
                printf("R values for Frame %d:\n", frame + 1);
                printArray(R, P + 1);

                // Calculate and print alpha values
                printf("Alpha values for Frame %d:\n", frame + 1);
                FILE *file1 = fopen(outputfile, "a");
                Calculate_Ai(R, E, file1);
                fclose(file1);
            }
            else
            {
                printf("Frame %d is out of bounds. Skipping.\n", frame + 1);
            }
        }

        free(file1);
    }
    return 0;
}
