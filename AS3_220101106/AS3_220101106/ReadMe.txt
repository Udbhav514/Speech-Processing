========================================================================
    CONSOLE APPLICATION : Assignment_3 Project Overview
========================================================================

Levinson-Durbin Algorithm Implementation

This project implements the Levinson-Durbin algorithm in C++ to compute linear prediction coefficients (LPC) from audio samples. The code processes multiple frames of audio data, applies DC shift removal, normalization, and computes the LPC coefficients for 5 frame. The output coefficients are stored in a text file for further analysis.

Files
Assignment_3.cpp: The main source file containing the implementation of the Levinson-Durbin algorithm and related functions.
Features
Data Loading: Reads audio samples from a text file and stores them in an array. It also calculates the maximum absolute value, its index, and the sum of all data values.

DC Shift Removal and Normalization: The code removes the DC shift from the data and normalizes the values to a range of [-5000, 5000] based on the maximum absolute value.

Levinson-Durbin Algorithm: Computes the LPC coefficients using the Levinson-Durbin recursion. The algorithm calculates the auto-correlation values (R) and then solves for the prediction coefficients (alpha).

Frame Processing: The code processes five frames around the frame with the maximum absolute value. It takes 800 samples before and after the maximum index, then divides them into five frames for analysis.

Output: The computed LPC coefficients for each frame and they are stored in a text file.

Usage
Input Files: The input audio data should be stored in text files named in the format 220101106_u_X.txt, where X is the sample number.

Execution:

Compile the code using a C++ compiler (e.g., g++).
Run the executable. The program will process 20 files sequentially.
Output Files: The output files containing the LPC coefficients are stored in text files named 220101106_u_X_ai.txt, where X corresponds to the input file number.

Functions
double* loaddata(const char* file, int* valuecount, double* max, int* index, double* sum): Loads data from the input file, calculates the sum, maximum value, and index, and returns the data array.

double find_Ri(double* input, int k): Calculates the auto-correlation value R for a given shift k.

void Calculate_Ai(double R[], double E[], FILE* file): Applies the Levinson-Durbin algorithm to calculate LPC coefficients and writes them to the output file.

void printArray(double* arr, int size): Prints an array of doubles to the console.

Notes
Ensure the input files are correctly formatted with one sample per line.
The program handles out-of-bounds conditions for frames and will skip any frames that exceed the input data size.
Requirements
C++ compiler (e.g., g++)
Input files in text format


Assignment_3.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

Assignment_3.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

Assignment_3.cpp
    This is the main application source file.

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named Assignment_3.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
