========================================================================

        Assignment_4: Cepstral Coefficient Calculation

========================================================================

Steps for Compilation and Execution
    Step 1: Compile the Program
    To compile the code, use a C++ compiler. For example, using GCC:

    g++ Assignment_4.cpp -o assignment4 -lm
    (you can build the solution directly in Visual studio)
    This will generate an executable named assignment4.

    Step 2: Prepare Input Files
    Ensure that the input files are present in the input/ directory with names in the format 220101106_i_X.txt where X ranges from 1 to 20.

    Step 3: Run the Program
    To execute the program:
    ./assignment4
    The program will process the input files and output the cepstral coefficients and the average cepstral coefficients into the respective output files.

    Step 4: Check Output Files
    After execution, two files will be generated:

    220101106_i_ci.txt: Contains the cepstral coefficients for each frame in each input file.
    220101106_avg_i_ci.txt: Contains the average cepstral coefficients for all files.

Execution Flow

    Loading Data:
    The program reads data from 30 input files.
    Each file contains speech samples.
    It computes the sum, maximum value, and DC shift of the data.

    Data Normalization:
    The data is normalized by applying a factor based on the maximum value (5000/max_value).

    Frame Processing:
    The data is divided into frames of 320 samples.
    The program selects 5 frames around the maximum amplitude in the signal (2 frames before, 2 after).

    Hamming Window:
    The program applies the Hamming window to each frame to minimize spectral leakage.

    Autocorrelation & LPC:
    Autocorrelation coefficients (Ri) are calculated for each frame.
    Levinson-Durbin recursion is used to estimate Linear Prediction Coefficients (ai).

    Cepstral Coefficients Calculation:
    The cepstral coefficients are calculated from the LPC coefficients and stored in the output file.
    A raised sine window is applied to the cepstral coefficients.

    Average Cepstral Coefficients:
    After processing all files, the program computes the average cepstral coefficients across all files and stores them in a separate file.


AppWizard has created this Assignment_4 application for you.

This file contains a summary of what you will find in each of the files that
make up your Assignment_4 application.


Assignment_4.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

Assignment_4.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

Assignment_4.cpp
    This is the main application source file.

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named Assignment_4.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
