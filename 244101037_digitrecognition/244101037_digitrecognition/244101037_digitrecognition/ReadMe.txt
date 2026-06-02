========================================================================
    CONSOLE APPLICATION : 244101037_digitrecognition Project Overview
========================================================================

AppWizard has created this 244101037_digitrecognition application for you.

This file contains a summary of what you will find in each of the files that
make up your 244101037_digitrecognition application.

***************************************Important******************************************
- Open this project in Visual studio 2010 and build the solution using ctrl+shift+B.
- Once the solution is build run the solution using f5 key.
- This folder contains all the recquired files and it will train the model based on the 70 files.
- In the next module which is the testing module 71 to 80 files per digit will be used for the testing part.
- Here total 10 models will be formed by using 70 files and this 10 model are stored in the files with name like this 244101037_digit_0_matrices.txt
- After this step this files can be trasnfered in the testing module with the centroid_data.txt(codebook) and run the testing module
******************************************************************************************

244101037_digitrecognition.vcxproj
    This is the main project file for VC++ projects generated using an Application Wizard.
    It contains information about the version of Visual C++ that generated the file, and
    information about the platforms, configurations, and project features selected with the
    Application Wizard.

244101037_digitrecognition.vcxproj.filters
    This is the filters file for VC++ projects generated using an Application Wizard. 
    It contains information about the association between the files in your project 
    and the filters. This association is used in the IDE to show grouping of files with
    similar extensions under a specific node (for e.g. ".cpp" files are associated with the
    "Source Files" filter).

244101037_digitrecognition.cpp
    This is the main application source file.

    # Digit Recognition using HMM

This project implements a digit recognition system using Hidden Markov Models (HMM) and speech processing techniques. The system processes audio recordings of spoken digits and classifies them using feature extraction and HMM-based pattern recognition.

## Features

- Speech signal processing using LPC (Linear Predictive Coding)
- Cepstral coefficient extraction
- Vector quantization using LBG (Linde-Buzo-Gray) algorithm
- HMM training and classification
- Support for processing multiple audio files
- Automated model training for each digit

## Technical Details

### Parameters
- Frame size: 320 samples
- Number of cepstral coefficients: 12
- Number of HMM states: 5
- Observation sequence length: 150
- Number of different observations: 32
- Codebook size: 32
- Number of digits supported: 10
- Files per digit: 70

### Key Components

1. **Feature Extraction**
   - DC shift removal and normalization
   - Hamming window application
   - LPC coefficient calculation using Levinson-Durbin algorithm
   - Cepstral coefficient computation
   - Raised sine window application

2. **Vector Quantization**
   - LBG algorithm implementation
   - Centroid computation and splitting
   - Distortion calculation using Tokura's distance
   - Codebook generation

3. **HMM Implementation**
   - Forward algorithm
   - Backward algorithm
   - Viterbi algorithm
   - Model parameter re-estimation

## File Structure

- Main source file: `244101037_digitrecognition.cpp`
- Required input files:
  - `Trasnsition_matirx.txt`
  - `state_matrix.txt`
  - `PI.txt`
- Generated output files:
  - `centroid_data.txt`
  - `HMM_digit_X_matrices.txt` (where X is the digit number)

## Dataset Requirements

The program expects input files in the following format:
- Path: `244101037_dataset/English/txt/`
- Naming convention: `244101037_E_D_F.txt`
  - D: digit number (0-9)
  - F: file number (1-70)

## Dependencies

- C++ Standard Library
- Math Library
- Vector STL container
- File I/O capabilities

## Algorithm Flow

1. **Preprocessing**
   ```
   For each audio file:
   - Remove DC shift
   - Apply normalization
   - Divide into frames
   - Apply hamming window
   ```

2. **Feature Extraction**
   ```
   For each frame:
   - Calculate R values
   - Compute LPC coefficients
   - Calculate cepstral coefficients
   - Apply raised sine window
   ```

3. **Codebook Generation**
   ```
   - Initialize first centroid
   - Split centroids until desired size
   - Compute distortion
   - Reassign vectors to nearest centroid
   - Update centroids
   ```

4. **HMM Training**
   ```
   For each digit:
   - Initialize model parameters
   - Calculate forward and backward probabilities
   - Update model parameters
   - Repeat until convergence
   - Store final model
   ```

## Usage

1. Ensure all input files are present in the correct directory structure
2. Compile the program using a C++ compiler
3. Run the executable
4. The program will generate model files for each digit

## Performance Considerations

- Minimum value for state probability: 1e-30
- Convergence threshold for distortion: 0.0001
- Maximum iterations: 1000 per training sequence

## Output

The program generates:
1. Codebook data in `centroid_data.txt`
2. Individual HMM models for each digit in separate files
3. Each model file contains:
   - Initial state probabilities
   - State transition matrix
   - Observation probability matrix

## Error Handling

- File opening failures
- Memory allocation checks
- Array bounds checking
- Numerical stability considerations

## Notes

- The program uses 1-based indexing for cepstral coefficients
- Matrix operations are optimized for HMM calculations
- Vector quantization uses Tokura's distance measure
- Model parameters are averaged across all training files for each digit

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named 244101037_digitrecognition.pch and a precompiled types file named StdAfx.obj.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" comments to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
