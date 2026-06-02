// 220101106_Kmeans_Assignment5.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <ctime>
using namespace std;

const int P = 12;	//no of Capstral co-efficients 

char readline[500];	//To readline from the CSV file

double tempdata[P];	//Store one row of cepstral co-efficients 

double Universe[6500][12];//Array to store the input data

double centroid[8][12]; //Array to store vlaue of the centroid

int rownumber = 0;  //Indicate current row being filled in the Universe array

vector<vector<int>> centroid_data(8); //Store the indexes of the vector belonging to one cluster


//Function to read .csv file and store the data in Universe array
void dataread()
{
    //Opening file
    FILE *file = fopen("Universe.csv", "r");
    if (file == NULL)
    {
        perror("Error while opening the file");
        return;
    }

    //fgets is used to read one line from the .csv file 
    while (fgets(readline, sizeof(readline), file))
    {        
        //to find the number of tokens in our case it will be 12
        char *number;
        int index = 0;

        //Get number of tokens seprated by ,
        number = strtok(readline, ",");
        while (number != NULL && index < P)
        {
            //Convert string to double and store it into temp array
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

    for (int j = 0; j < 8; j++)
    {
        for (int i = 0; i < P; i++)
        {

            centroid[j][i] = Universe[j][i];
        }
    }
}

// Function to compute the thokura's distance
// This function takes to array containing ci's as input and reutrn the distance between them
double thokurasDistance(double c1[], double c2[])
{

    // Weights as per the given in the assignment
    double weights[P] = {1.0, 3.0, 7.0, 13.0, 19.0, 22.0, 25.0, 33.0, 42.0, 50.0, 56.0, 61.0};

    double distance = 0;
    for (int i = 0; i < P; i++)
    {
        double diff = c1[i] - c2[i];
        distance += weights[i] * diff * diff;
    }
    return distance;
}

//Fucntion to map vectors to the centroids
void load_data_centroid()
{
	//Clearing culster data from previous iteration
        centroid_data.clear(); 
		centroid_data.resize(8); 
		
    
	//run loop for each element in the universe
    for (int i = 0; i < rownumber; i++)
    {
        double EuclidianMindistance = DBL_MAX;
        double Eculidiandistance = 0;
        int Clusternumber = -1;

		//Find distance from each cluster
        for (int j = 0; j < 8; j++)
        {
            Eculidiandistance += thokurasDistance(Universe[i], centroid[j]);

            // If minimum distance is found then update the minimum distance and update the cluster index
            if (Eculidiandistance < EuclidianMindistance)
            {
                EuclidianMindistance = Eculidiandistance;
                Clusternumber = j;
            }
            Eculidiandistance = 0;
        }
         //Push index of the ci's to the respective cluster vector in centroid_data  (Just storing index not whole vector)
        //Basically keeping track elements in the cluster
        centroid_data[Clusternumber].push_back(i);
    }
}

//Function to compute new centroids
void compute_centroid()
{
    //For each centroid calculate new centroid
    for (int i = 0; i < centroid_data.size(); i++)
    {
        //If the centroid is empty then skip it
		if (centroid_data[i].empty()) 
            continue;

		vector<long double> sum_vector(P, 0.0);
		for(int j=0; j<centroid_data[i].size(); j++){
			for(int k=0; k<P; k++){
				sum_vector[k]+=Universe[centroid_data[i][j]][k];
			}
		}

        //Update the new centroid for each centroid
		for(int k=0; k<P; k++){
			centroid[i][k] = sum_vector[k]/centroid_data[i].size();
		}
    }
}

//Function to compute distortion
double compute_distortion(){
    double distortion=0;
	int total=0;

    //For each centroid running one loop
    for (int i = 0; i < centroid_data.size(); i++)
    {
        //Calculating total number of elements
		total+=centroid_data[i].size();

        //for each vector in one centroid find the distortion using thokuras distance and add it
        for (int j = 0; j < centroid_data[i].size(); j++)
        {
            distortion+=thokurasDistance(centroid[i], Universe[centroid_data[i][j]]);
        }
        
    }

    //Returning the average distortion
    return distortion/(double)total;
}

int _tmain(int argc, _TCHAR *argv[])
{
    //Reading data file
    dataread();
    int m=0;
    double dis=0, newdis=0;

    //Run loop till difference in distortion is 0.00001
	while(1){
        //map the vectors to centroids
        load_data_centroid();

        //Compute distortion
        newdis = compute_distortion();

        //Check if distortion is less than 0.00001 or not
        if(abs(newdis-dis) <0.00001)
			break;
        cout << "Iteration: " << m<< " Distortion: " << newdis <<endl; 
        dis=newdis;
        m++;

        //IF distortion is high then compute new centroids
        compute_centroid();
	}

	for (int i = 0; i < centroid_data.size(); i++)
    {
        cout << "data is centroid: "<< i  << " " <<centroid_data[i].size() << endl;
    }

    return 0;
}
