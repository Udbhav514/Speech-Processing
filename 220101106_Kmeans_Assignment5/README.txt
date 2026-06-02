========================================================================
    CONSOLE APPLICATION : 220101106_Kmeans_Assignment5 Project Overview
========================================================================

Features
    K-means clustering: Partitions input data into 8 clusters.
    Thokura's distance: A weighted distance measure.
    Dynamic Centroid Calculation: Iteratively updates centroids based on assigned clusters.
    Distortion Calculation: Tracks and minimizes distortion across iterations.

File Description
    220101106_Kmeans_Assignment5.cpp: The main file containing the K-means algorithm.
    Universe.csv: The CSV file containing the input data, with each row consisting of 12 cepstral coefficient values separated by commas.

Compilation
    Open a terminal and navigate to the directory containing the code.
    Excecute this command:
    g++ -o kmeans 220101106_Kmeans_Assignment5.cpp

Run
    ./kmeans  --On linux
    kmeans.exe --On windows

Output
    The program will output the iteration number and the current distortion value after each iteration.
    After the program converges, the size of each cluster (i.e., the number of data points assigned to each centroid) will be displayed.

AppWizard has created this 220101106_Kmeans_Assignment5 application for you.

This file contains a summary of what you will find in each of the files that
make up your 220101106_Kmeans_Assignment5 application.


220101106_Kmeans_Assignment5.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

220101106_Kmeans_Assignment5.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

220101106_Kmeans_Assignment5.cpp
    This is the main application source file.

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named 220101106_Kmeans_Assignment5.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
