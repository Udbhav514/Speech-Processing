Speech Detection (YES/NO) using Energy + ZCR

This program detects whether a spoken word in a speech file is "YES" or "NO" based on Energy and Zero Crossing Rate (ZCR) features.

-> Code Overview

Input: Speech file (.txt) containing raw samples.

Processing Steps:

Load samples from file.

Preprocess → DC shift removal + normalization.

Estimate background noise using first few frames.

Detect word boundaries using energy threshold.

Extract word segment.

Compute average energy + average ZCR over frames.

Decision:

High energy + High ZCR → YES

High energy + Low ZCR → NO

Otherwise → Uncertain

-> How to Compile & Run (Visual Studio 2010)

Open Visual Studio 2010.

Create a new Win32 Console Application project.

Add 220101106_Assgn1.cpp to the project.

Build the solution (Ctrl + Shift + B).

Prepare your speech file (e.g., speech.txt, yes1.txt etc) with samples.

Run the program:

Press F5 to start debugging.

When prompted, enter your speech filename (e.g., speech.txt).

Program will print step-wise analysis and final decision.

-> Debugging Tip

If you want to step through execution:

Place a breakpoint before the final return 0;.

Run with F5 (Debug → Start Debugging).

Inspect variables and outputs in the Output Window.