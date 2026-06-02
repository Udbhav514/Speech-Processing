========================================================================
    CONSOLE APPLICATION : 244101037_digittesting Project Overview
========================================================================

AppWizard has created this 244101037_digittesting application for you.

This file contains a summary of what you will find in each of the files that
make up your 244101037_digittesting application.

*****************************************Important*************************************************************
- First take all the model files and centroid_data(codebook centroid) file from the training and store in this folder.
- Open this project in Visual studio 2010 and build the solution using ctrl+shift+B.
- Once the solution is build run the solution using f5 key.
- You have two options one is to run the testing file from 70 to 80 and other is to give live input.
  for this option you have to input 1 or 2 in the terminal.
  code is in infinite loop so you can just keep entering the input and you will get the desired results
***************************************************************************************************************

244101037_digittesting.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

244101037_digittesting.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

244101037_digittesting.cpp
    This is the main application source file.

# Digit Recognition Using Hidden Markov Model

## Overview
This project implements a digit recognition system using Hidden Markov Models (HMM). The system can recognize spoken digits by analyzing their acoustic features through cepstral coefficients and using trained HMM models for classification. It supports both batch testing using pre-recorded audio files and live audio recognition.

## Features
- Recognition of spoken digits (0-9)
- Supports both pre-recorded audio testing and live audio recording
- Uses cepstral coefficients for feature extraction
- Implements HMM with forward algorithm for pattern recognition
- Real-time audio capture and processing
- Includes hamming window and raised sine window implementations

## Technical Specifications
- Frame Size: 320 samples
- Number of Cepstral Coefficients: 12
- HMM States: 5
- Observation Sequence Length: 150
- Codebook Size: 32
- Sample Rate: 16025 Hz

## Prerequisites
- Windows operating system (uses Windows.h for audio recording)
- C++ compiler supporting Windows API
- Required libraries:
  - Standard C++ libraries
  - Windows Multimedia library (winmm.lib)

## File Structure
The project expects the following files:
- `centroid_data.txt`: Contains codebook centroids for vector quantization
- `HMM_digit_X_matrices.txt`: HMM model parameters for each digit (X from 0 to 9)
- Dataset structure: `244101037_dataset/English/txt/244101037_E_X_Y.txt`
  - X: digit (0-9)
  - Y: utterance number

## Key Functions
- `loaddata()`: Reads and normalizes audio data from files
- `hammingwindow()`: Applies Hamming window to the signal
- `thokurasDistance()`: Computes distance between feature vectors
- `capstralcoefficients()`: Calculates cepstral coefficients
- `forward_algorithm()`: Implements HMM forward algorithm
- `StartRecord()`: Handles live audio recording
- `PlayRecord()`: Plays back recorded audio

## Usage
1. Run the program and choose operation mode:
   - Enter 1 for testing with pre-recorded dataset
   - Enter 2 for live audio recognition

### Testing Mode
```cpp
// Tests files from 70 to 80 for each digit (0-9)
// Files should follow the naming convention:
244101037_dataset/English/txt/244101037_E_X_Y.txt
```

### Live Recognition Mode
1. When prompted, speak the digit
2. Recording duration: 3 seconds
3. System will process and display the recognized digit

## Performance Considerations
- The system uses normalized audio inputs
- Implements DC shift correction
- Uses vector quantization with a codebook
- Applies both Hamming and raised sine windows for better feature extraction

## Error Handling
- Checks for file opening failures
- Validates audio recording device availability
- Handles memory allocation failures
- Validates frame boundaries

## Notes
- Live recording is configured for 3-second duration
- Audio is captured at 16025 Hz sample rate
- The system expects pre-trained HMM models
- Centroids should be pre-computed and stored in centroid_data.txt

## Dependencies
- Windows Multimedia System
- C++ Standard Library
- Math Library

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named 244101037_digittesting.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
