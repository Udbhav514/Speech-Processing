// 220101106_HMM2.cpp : Defines the entry point for the console application.
//
#include "stdafx.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;

// ============================================================================
// FUNCTION: parseModelFile
// Reads A, B, and Pi matrices from the model file
// ============================================================================
void parseModelFile(const string &fname,
                    vector<vector<double>> &A,
                    vector<vector<double>> &B,
                    vector<double> &Pi)
{
    ifstream file(fname.c_str());
    if (!file.is_open())
    {
        cerr << "Unable to open model file: " << fname << endl;
        exit(1);
    }

    string line, current = "";
    while (getline(file, line))
    {
        if (line.empty())
            continue;

        if (line.find("A Matrix") != string::npos)
        {
            current = "A";
            continue;
        }
        else if (line.find("B Matrix") != string::npos)
        {
            current = "B";
            continue;
        }
        else if (line.find("PI Matrix") != string::npos)
        {
            current = "PI";
            continue;
        }

        stringstream ss(line);
        vector<double> row;
        double value;
        while (ss >> value)
            row.push_back(value);

        if (current == "A" && !row.empty())
            A.push_back(row);
        else if (current == "B" && !row.empty())
            B.push_back(row);
        else if (current == "PI" && !row.empty())
            Pi.insert(Pi.end(), row.begin(), row.end());
    }

    file.close();
}

// ============================================================================
// FUNCTION: readObservations
// Reads observation sequence (integers) from file
// ============================================================================
vector<int> readObservations(const string &fname)
{
    ifstream in(fname.c_str());
    if (!in)
    {
        cerr << "Error opening observation file: " << fname << endl;
        exit(1);
    }

    vector<int> obs;
    int x;
    while (in >> x)
        obs.push_back(x);

    in.close();
    return obs;
}

// ============================================================================
// FUNCTION: viterbiPath
// Computes most likely state sequence for observation O
// ============================================================================
vector<int> viterbiPath(const vector<vector<double>> &A,
                        const vector<vector<double>> &B,
                        const vector<double> &Pi,
                        const vector<int> &O,
                        double &finalProb)
{
    int N = (int)A.size();
    int T = (int)O.size();

    vector<vector<double>> delta(T, vector<double>(N));
    vector<vector<int>> back(T, vector<int>(N));

    // Initialization
    for (int i = 0; i < N; ++i)
    {
        delta[0][i] = Pi[i] * B[i][O[0] - 1];
        back[0][i] = 0;
    }

    // Recursion
    for (int t = 1; t < T; ++t)
    {
        for (int j = 0; j < N; ++j)
        {
            double maxVal = -1;
            int argMax = 0;

            for (int i = 0; i < N; ++i)
            {
                double score = delta[t - 1][i] * A[i][j];
                if (score > maxVal)
                {
                    maxVal = score;
                    argMax = i;
                }
            }

            delta[t][j] = maxVal * B[j][O[t] - 1];
            back[t][j] = argMax;
        }
    }

    // Termination
    finalProb = -1;
    int bestFinal = 0;
    for (int i = 0; i < N; ++i)
    {
        if (delta[T - 1][i] > finalProb)
        {
            finalProb = delta[T - 1][i];
            bestFinal = i;
        }
    }

    // Backtrack
    vector<int> path(T);
    path[T - 1] = bestFinal;
    for (int t = T - 2; t >= 0; --t)
        path[t] = back[t + 1][path[t + 1]];

    return path;
}

// ============================================================================
// FUNCTION: forwardScaled
// Computes scaled Forward probability log10 P(O|λ)
// ============================================================================
double forwardScaled(const vector<vector<double>> &A,
                     const vector<vector<double>> &B,
                     const vector<double> &Pi,
                     const vector<int> &O)
{
    int N = (int)A.size();
    int T = (int)O.size();

    vector<vector<double>> alpha(T, vector<double>(N));
    vector<double> scale(T, 0.0);

    // Initialization
    for (int i = 0; i < N; ++i)
    {
        alpha[0][i] = Pi[i] * B[i][O[0] - 1];
        scale[0] += alpha[0][i];
    }

    if (scale[0] == 0)
        scale[0] = 1e-300;
    scale[0] = 1.0 / scale[0];

    for (int i = 0; i < N; ++i)
        alpha[0][i] *= scale[0];

    // Recursion
    for (int t = 1; t < T; ++t)
    {
        for (int j = 0; j < N; ++j)
        {
            double sumVal = 0.0;
            for (int i = 0; i < N; ++i)
                sumVal += alpha[t - 1][i] * A[i][j];

            alpha[t][j] = sumVal * B[j][O[t] - 1];
            scale[t] += alpha[t][j];
        }

        if (scale[t] == 0)
            scale[t] = 1e-300;
        scale[t] = 1.0 / scale[t];

        for (int j = 0; j < N; ++j)
            alpha[t][j] *= scale[t];
    }

    // Compute log probability
    double logProb = 0.0;
    for (int t = 0; t < T; ++t)
        logProb += log10(1.0 / scale[t]);

    return logProb;
}

// ============================================================================
// MAIN
// ============================================================================
int _tmain(int argc, _TCHAR *argv[])
{
    string modelFile, obsFile;

    cout << "Enter model file name: ";
    cin >> modelFile;
    cout << "Enter observation sequence file: ";
    cin >> obsFile;

    vector<vector<double>> A, B;
    vector<double> Pi;
    vector<int> O;

    parseModelFile(modelFile, A, B, Pi);
    O = readObservations(obsFile);

    cout << "\nExecuting HMM Problem 2...\n";

    double vitProb = 0.0;
    vector<int> bestSeq = viterbiPath(A, B, Pi, O, vitProb);
    double logP = forwardScaled(A, B, Pi, O);

    cout << fixed << setprecision(12);
    cout << "\nMost Probable State Sequence (Viterbi):\n";
    for (int s = 0; s < (int)bestSeq.size(); ++s)
        cout << bestSeq[s] + 1 << " ";
    cout << endl;

    cout << "\nViterbi Probability = " << scientific << vitProb << endl;
    cout << "Log10 P(O | λ)      = " << logP << endl;

    return 0;
}
