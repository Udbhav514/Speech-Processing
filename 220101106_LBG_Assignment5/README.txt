========================================================================
    CONSOLE APPLICATION : 220101106_LBG_Assignment5 Project Overview
========================================================================

Features
    LBG Algorithm: Progressive refinement of codebook by splitting centroids.
    Thokura's Distance: Weighted distance measure used to assign data points to the nearest centroid.
    Codebook Generation: Produces a codebook with 8 centroids for the given dataset.
    Distortion Calculation: Monitors the average distortion to ensure convergence of the centroids.

Algorithm Overview

Initialization:
    The first centroid is initialized as the average of all data points.

Cluster Assignment:
    The Thokura's distance is used to assign each data point to the nearest centroid.

Centroid Update:
    New centroids are computed by averaging the data points in each cluster.

Distortion Calculation:
    The distortion is calculated as the average Thokura's distance between data points and their assigned centroids.
    If the change in distortion between iterations is less than a threshold (0.00001), the centroids are considered stable.

Splitting:
    Once the centroids are stable, each centroid is split into two new centroids by perturbing the values slightly.

Iteration:
    The process of cluster assignment, centroid update, and splitting is repeated until the desired number of centroids (8) is reached.


Compilation Instructions
    Open a terminal and navigate to the directory containing the 220101106_LBG_Assignment5.cpp file.

    Compile the code using the following command
        g++ -o lbg 220101106_LBG_Assignment5.cpp

Running the Program
    On Linux/MacOS: ./lbg
    On Windows:lbg.exe

Example Output
    Iteration: 0 Distortion: 1234.56
    Iteration: 1 Distortion: 1000.45
    ...
    Splitting of centroid happened
    Iteration: 0 Distortion: 789.12
    ...

    Data in centroid 0: 100
    Data in centroid 1: 95
    ...
    Final centroids are:
    Centroid - 1
    1.23 2.34 3.45 4.56 ...
    Centroid - 2
    1.12 2.23 3.34 4.45 ...


AppWizard has created this 220101106_LBG_Assignment5 application for you.

This file contains a summary of what you will find in each of the files that
make up your 220101106_LBG_Assignment5 application.


220101106_LBG_Assignment5.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

220101106_LBG_Assignment5.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

220101106_LBG_Assignment5.cpp
    This is the main application source file.

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named 220101106_LBG_Assignment5.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
