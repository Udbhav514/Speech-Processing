// 220101106_LBG_Assignment5.cpp : Defines the entry point for the console application.

#include "stdafx.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <ctime>
using namespace std;

const int P = 12;                     // no of Capstral co-efficients
const int C = 8;                      // Size of the code book
double Universe[6500][12];            // Array to store the input data
int rownumber = 0;                    // Indicate current row being filled in the Universe array
char readline[500];                   // To readline from the CSV file
double tempdata[P];                   // Store one row of cepstral co-efficients
double centroid[8][12];               // Array to store vlaue of the centroid
vector<vector<int>> centroid_data(C); // Store the indexes of the vector belonging to one cluster
int centroid_count = 1, temp = 1;     // Current centroid count in LBG

// Function to compute the thokura's distance
// This function takes to array containing ci's as input and reutrn the distance between them
double thokurasDistance(double c1[], double c2[])
{
    // Weights as per the given in the previous assignment
    double weights[P] = {1.0, 3.0, 7.0, 13.0, 19.0, 22.0, 25.0, 33.0, 42.0, 50.0, 56.0, 61.0};

   double distance=0;
   for(int i=0;i<n;i++){
	   double diff=(c1[i]-c2[i]);
	   distance+=(diff*diff*weights[i]);
   }
    return distance;
}

// Function to read .csv file and store the data in Universe array
void dataread()
{
    // Opening file
    FILE *file = fopen("Universe.csv", "r");
    if (file == NULL)
    {
        perror("Error while opening the file");
        return;
    }

    // fgets is used to read one line from the .csv file
    while (fgets(readline, sizeof(readline), file))
    {
        // to find the number of tokens in our case it will be 12
        char *number;
        int index = 0;

        // Get number of tokens seprated by ,
        number = strtok(readline, ",");
        while (number != NULL && index < P)
        {
            // Convert string to double and store it into temp array
            tempdata[index] = strtod(number, NULL);
            index++;
            number = strtok(NULL, ",");
        }
        for (int i = 0; i < P; i++)
        {
            Universe[rownumber][i] = tempdata[i];
        }
        rownumber++;
    }
    fclose(file);
}

// Fucntion to map vectors to the centroids
void load_data_centroid()
{
    // Clearing culster data from previous iteration and resize it for 8 size but we are using only culster equals to centroid_count
    centroid_data.clear();
    centroid_data.resize(C);

    // run loop for each element in the universe
    for (int i = 0; i < rownumber; i++)
    {
        double ThokurasMindistance = DBL_MAX;
        double Thokuradistance = 0;
        int Clusternumber = -1;

        // Find distance from each cluster for each element
        for (int j = 0; j < centroid_count; j++)
        {
            Thokuradistance += thokurasDistance(Universe[i], centroid[j]);

            // If minimum distance is found then update the minimum distance and update the cluster index
            if (Thokuradistance < ThokurasMindistance)
            {
                ThokurasMindistance = Thokuradistance;
                Clusternumber = j;
            }
            Thokuradistance = 0;
        }

        // Push index of the ci's to the respective cluster vector in centroid_data  (Just storing index not whole vector)
        // Basically keeping track elements in the cluster
        if (Clusternumber != -1)
            centroid_data[Clusternumber].push_back(i);
    }
}

// Function to compute new centroids
void compute_centroid()
{

    // For each centroid calculate new centroid
    for (int i = 0; i < centroid_count; i++)
    {
        // If the centroid is empty then skip it
        if (centroid_data[i].empty())
            continue;

        double sum[P];
        for (int i = 0; i < P; i++)
            sum[i] = 0;

        for (int j = 0; j < centroid_data[i].size(); j++)
        {
            for (int k = 0; k < P; k++)
            {
                sum[k] += Universe[centroid_data[i][j]][k];
            }
        }

        // Update the new centroid for each centroid
        for (int k = 0; k < P; k++)
        {
            centroid[i][k] = sum[k] / (double)centroid_data[i].size();
        }
    }
}

// Function to compute distortion
double compute_distortion()
{
    double distortion = 0;
    int total = 0;

    // For each centroid running one loop
    for (int i = 0; i < centroid_count; i++)
    {
        // Calculating total number of elements
        total += centroid_data[i].size();

        // for each vector in one centroid find the distortion using thokuras distance and add it
        for (int j = 0; j < centroid_data[i].size(); j++)
        {
            distortion += thokurasDistance(centroid[i], Universe[centroid_data[i][j]]);
        }
    }

    // Returning the average distortion
    return distortion / (double)total;
}

// Function to calulate first centroid
void initialize_centroid()
{

    vector<long double> sum(P, 0.0);

    // Find sum of all corresponding ci's
    for (int i = 0; i < rownumber; i++)
    {
        for (int j = 0; j < P; j++)
        {
            sum[j] += Universe[i][j];
        }
    }

    // Find average
    // Basically it is centroid of whole universe of data
    for (int j = 0; j < P; j++)
    {
        centroid[0][j] = sum[j] / (long double)rownumber;
    }
}

// Spliting the centroids
void split(int centroid_count)
{

    // Splitting parater is constant
    double e = 0.03;

    // spit all the centroid into two parts
    for (int i = 0; i < centroid_count; i++)
    {
        int newcenter = 2 * i;
        for (int j = 0; j < P; j++)
        {

            // Creating new centroid
            centroid[centroid_count + i][j] = centroid[i][j] * (1 - e);
            centroid[i][j] = centroid[i][j] * (1 + e);
        }
    }
}

int _tmain(int argc, _TCHAR *argv[])
{

    // Read data from file
    dataread();
    int m = 0;
    double dis = 0, newdis = 0;

    // Initialize first centroid
    initialize_centroid();

    // run loop till desired codebook size is reached
    while (centroid_count <= C)
    {
        // Once we have found stable code book spit the code book into two parts and continue the process
        if (centroid_count == C)
        {
            break;
        }
        printf("Spliting of centroid happened\n");
        split(centroid_count);
        centroid_count *= 2;

        while (1)
        {

            // Map vectors to centroids
            load_data_centroid();

            // Compute distortion
            newdis = compute_distortion();

            // Check if distortion is less than 0.00001 or not
            // If yes split the code book in two parts
            if (abs(newdis - dis) < 0.0001)
                break;

            printf("Iteration: %d Distortion: %lf\n", m, newdis);
            dis = newdis;

            // If distortion is high then compute new centroids
            compute_centroid();
            m++;
        }

        printf("Final centroids for Centroid: %d\n", centroid_count);
        for (int i = 0; i < centroid_count; i++)
        {
            printf("Centroid - %d\n", i + 1);
            for (int j = 0; j < P; j++)
            {
                cout << centroid[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Printing number of values in each centroid
    for (int i = 0; i < centroid_data.size(); i++)
    {
        printf("Data is centroid %d : %d\n", i + 1, centroid_data[i].size());
    }
    return 0;
}
