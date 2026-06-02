// 220101106_HMM1_Scaled.cpp : Entry point for HMM Forward Algorithm (Scaled)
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
// Loads A, B and Pi matrices from model file
// Skips titles like: "A Matrix", "B Matrix", "PI Matrix"
// ============================================================================
void loadModel(const string &fileName,
               vector<vector<double>> &A,
               vector<vector<double>> &B,
               vector<double> &Pi)
{
    ifstream fin(fileName.c_str());
    if (!fin)
    {
        cerr << "Cannot open model file: " << fileName << endl;
        exit(1);
    }

    string line, section = "";
    vector<vector<double>> *matPtr = NULL;

    while (getline(fin, line))
    {
        if (line.empty())
            continue;

        if (line.find("A Matrix") != string::npos)
        {
            section = "A";
            matPtr = &A;
            continue;
        }
        if (line.find("B Matrix") != string::npos)
        {
            section = "B";
            matPtr = &B;
            continue;
        }
        if (line.find("PI Matrix") != string::npos)
        {
            section = "PI";
            matPtr = NULL;
            continue;
        }

        // ignore other headers
        if (line.find("Matrix") != string::npos || line.find("MATRICES") != string::npos)
            continue;

        stringstream ss(line);
        double x;
        vector<double> row;

        while (ss >> x)
            row.push_back(x);

        if (row.empty())
            continue;

        if (section == "A")
            A.push_back(row);
        else if (section == "B")
            B.push_back(row);
        else if (section == "PI")
            Pi.insert(Pi.end(), row.begin(), row.end());
    }
    fin.close();
}

// ============================================================================
// Reads observation sequence (integers) from file
// ============================================================================
vector<int> loadObservations(const string &fileName)
{
    ifstream fin(fileName.c_str());
    if (!fin)
    {
        cerr << "Cannot open observation file: " << fileName << endl;
        exit(1);
    }

    vector<int> obs;
    int temp;
    while (fin >> temp)
        obs.push_back(temp);
    fin.close();
    return obs;
}

// ============================================================================
// Scaled Forward Algorithm (returns log10 P(O|Lambda))
// ============================================================================
double scaledForward(const vector<vector<double>> &A,
                     const vector<vector<double>> &B,
                     const vector<double> &Pi,
                     const vector<int> &O)
{
    int N = (int)A.size(); // number of states
    int T = (int)O.size(); // length of observation sequence

    vector<vector<double>> alpha(T, vector<double>(N, 0.0));
    vector<double> scale(T, 0.0);

    // -------- Initialization --------
    for (int i = 0; i < N; i++)
    {
        int idx = O[0] - 1;
        alpha[0][i] = Pi[i] * B[i][idx];
        scale[0] += alpha[0][i];
    }

    if (scale[0] == 0)
        scale[0] = 1e-300;
    scale[0] = 1.0 / scale[0];

    for (int i = 0; i < N; i++)
        alpha[0][i] *= scale[0];

    // -------- Induction --------
    for (int t = 1; t < T; t++)
    {
        int obsIdx = O[t] - 1;
        scale[t] = 0;

        for (int j = 0; j < N; j++)
        {
            double cumulative = 0;
            for (int i = 0; i < N; i++)
                cumulative += alpha[t - 1][i] * A[i][j];

            alpha[t][j] = cumulative * B[j][obsIdx];
            scale[t] += alpha[t][j];
        }

        if (scale[t] == 0)
            scale[t] = 1e-300;
        scale[t] = 1.0 / scale[t];

        for (int j = 0; j < N; j++)
            alpha[t][j] *= scale[t];
    }

    // -------- Compute log P(O|λ) --------
    double logP = 0;
    for (int t = 0; t < T; t++)
        logP += log10(1.0 / scale[t]);

    return logP;
}

// ============================================================================
// MAIN
// ============================================================================
int _tmain(int argc, _TCHAR *argv[])
{
    string modelFile, obsFile;
    cout << "Model file: ";
    cin >> modelFile;
    cout << "Observation file: ";
    cin >> obsFile;

    vector<vector<double>> A, B;
    vector<double> Pi;
    vector<int> O;

    loadModel(modelFile, A, B, Pi);
    O = loadObservations(obsFile);

    if (A.empty() || B.empty() || Pi.empty() || O.empty())
    {
        cerr << "Invalid model or observation input." << endl;
        return 1;
    }

    double logProb = scaledForward(A, B, Pi, O);
    double prob = pow(10.0, logProb);

    cout << fixed << setprecision(12);
    cout << "\nlog10 P(O|λ) = " << logProb << endl;
    cout << "P(O|λ)        = " << scientific << prob << endl;

    return 0;
}
