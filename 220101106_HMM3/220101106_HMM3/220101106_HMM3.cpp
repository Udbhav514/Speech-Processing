// 220101106_HMM3.cpp : Baum-Welch Training using Log Domain (Rewritten Version)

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
// Constants
// ============================================================================
const double LOG_NULL = -1e300;    // acts as log(0)
const double EPSILON  = 1e-300;    // to avoid divide-by-zero
const double MIN_PROB = 1e-30;     // floor for probabilities

// ============================================================================
// Helper : Numerically stable log-sum-exp
// ============================================================================
double safeLogSum(double a, double b)
{
    if (a < b)
    {
        double temp = a;
        a = b;
        b = temp;
    }
    if (b == LOG_NULL)
        return a;

    double diff = b - a;
    if (diff < -50.0)
        return a;  // very small term
    return a + log(1.0 + exp(diff));
}

// ============================================================================
// Read model parameters A, B, Pi from file
// ============================================================================
void loadModel(const string &fname, vector<vector<double> > &A,
               vector<vector<double> > &B, vector<double> &Pi)
{
    ifstream fin(fname.c_str());
    if (!fin)
    {
        cerr << "Cannot open file: " << fname << endl;
        exit(1);
    }

    string line, section = "";
    while (getline(fin, line))
    {
        if (line.empty())
            continue;

        if (line.find("A Matrix") != string::npos) { section = "A"; continue; }
        if (line.find("B Matrix") != string::npos) { section = "B"; continue; }
        if (line.find("PI Matrix") != string::npos) { section = "PI"; continue; }
        if (line.find("Matrix") != string::npos) continue;

        stringstream ss(line);
        double x;
        vector<double> row;
        while (ss >> x) row.push_back(x);

        if (section == "A") A.push_back(row);
        else if (section == "B") B.push_back(row);
        else if (section == "PI") Pi.insert(Pi.end(), row.begin(), row.end());
    }

    fin.close();
}

// ============================================================================
// Read observation sequence file
// ============================================================================
vector<int> loadObservations(const string &fname)
{
    ifstream fin(fname.c_str());
    if (!fin)
    {
        cerr << "Cannot open observation file: " << fname << endl;
        exit(1);
    }

    vector<int> obs;
    int val;
    while (fin >> val)
        obs.push_back(val);
    fin.close();
    return obs;
}

// ============================================================================
// Forward-Backward in Log Domain
// ============================================================================
void forwardBackward(const vector<vector<double> > &A,
                     const vector<vector<double> > &B,
                     const vector<double> &Pi,
                     const vector<int> &O,
                     vector<vector<double> > &logAlpha,
                     vector<vector<double> > &logBeta,
                     double &logProb)
{
    int N = A.size();
    int T = O.size();

    logAlpha.assign(T, vector<double>(N, LOG_NULL));
    logBeta.assign(T, vector<double>(N, LOG_NULL));

    // ---- Forward pass ----
    for (int i = 0; i < N; i++)
    {
        double lp = (Pi[i] > 0) ? log(Pi[i]) : LOG_NULL;
        double lb = (B[i][O[0] - 1] > 0) ? log(B[i][O[0] - 1]) : LOG_NULL;
        logAlpha[0][i] = lp + lb;
    }

    for (int t = 1; t < T; t++)
    {
        for (int j = 0; j < N; j++)
        {
            double total = LOG_NULL;
            for (int i = 0; i < N; i++)
            {
                if (A[i][j] > 0)
                {
                    double term = logAlpha[t - 1][i] + log(A[i][j]);
                    total = safeLogSum(total, term);
                }
            }
            double lb = (B[j][O[t] - 1] > 0) ? log(B[j][O[t] - 1]) : LOG_NULL;
            logAlpha[t][j] = total + lb;
        }
    }

    // ---- Termination ----
    logProb = LOG_NULL;
    for (int i = 0; i < N; i++)
        logProb = safeLogSum(logProb, logAlpha[T - 1][i]);

    // ---- Backward pass ----
    for (int i = 0; i < N; i++)
        logBeta[T - 1][i] = 0.0;

    for (int t = T - 2; t >= 0; t--)
    {
        for (int i = 0; i < N; i++)
        {
            double total = LOG_NULL;
            for (int j = 0; j < N; j++)
            {
                if (A[i][j] > 0 && B[j][O[t + 1] - 1] > 0)
                {
                    double val = log(A[i][j]) + log(B[j][O[t + 1] - 1]) + logBeta[t + 1][j];
                    total = safeLogSum(total, val);
                }
            }
            logBeta[t][i] = total;
        }
    }
}

// ============================================================================
// Baum-Welch Algorithm (Log Version)
// ============================================================================
void trainHMM(vector<vector<double> > &A,
              vector<vector<double> > &B,
              vector<double> &Pi,
              const vector<int> &O,
              int maxIter = 50)
{
    int N = A.size();
    int M = B[0].size();
    int T = O.size();

    vector<vector<double> > logAlpha, logBeta;
    double prevLogP = -1e20;

    for (int iter = 0; iter < maxIter; iter++)
    {
        double logP;
        forwardBackward(A, B, Pi, O, logAlpha, logBeta, logP);

        vector<vector<double> > gamma(T, vector<double>(N, 0.0));
        vector<vector<vector<double> > > xi(T - 1, vector<vector<double> >(N, vector<double>(N, 0.0)));

        // --- E-step ---
        for (int t = 0; t < T - 1; t++)
        {
            double denom = LOG_NULL;
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    if (A[i][j] > 0 && B[j][O[t + 1] - 1] > 0)
                        denom = safeLogSum(denom, logAlpha[t][i] + log(A[i][j]) +
                                                  log(B[j][O[t + 1] - 1]) + logBeta[t + 1][j]);

            for (int i = 0; i < N; i++)
            {
                double logSumG = LOG_NULL;
                for (int j = 0; j < N; j++)
                {
                    if (A[i][j] > 0 && B[j][O[t + 1] - 1] > 0)
                    {
                        double lv = logAlpha[t][i] + log(A[i][j]) + log(B[j][O[t + 1] - 1]) +
                                    logBeta[t + 1][j] - denom;
                        xi[t][i][j] = exp(lv);
                        logSumG = safeLogSum(logSumG, lv);
                    }
                    else
                        xi[t][i][j] = 0.0;
                }
                gamma[t][i] = exp(logSumG);
            }
        }

        // Last gamma(T-1)
        double denomLast = LOG_NULL;
        for (int i = 0; i < N; i++)
            denomLast = safeLogSum(denomLast, logAlpha[T - 1][i] + logBeta[T - 1][i]);
        for (int i = 0; i < N; i++)
        {
            double lv = logAlpha[T - 1][i] + logBeta[T - 1][i] - denomLast;
            gamma[T - 1][i] = exp(lv);
        }

        // --- M-step ---
        for (int i = 0; i < N; i++)
            Pi[i] = gamma[0][i];

        for (int i = 0; i < N; i++)
        {
            double denom = 0.0;
            for (int t = 0; t < T - 1; t++)
                denom += gamma[t][i];
            if (denom < EPSILON) denom = EPSILON;

            for (int j = 0; j < N; j++)
            {
                double numer = 0.0;
                for (int t = 0; t < T - 1; t++)
                    numer += xi[t][i][j];
                A[i][j] = numer / denom;
            }
        }

        for (int j = 0; j < N; j++)
        {
            double denom = 0.0;
            for (int t = 0; t < T; t++)
                denom += gamma[t][j];
            if (denom < EPSILON) denom = EPSILON;

            for (int k = 0; k < M; k++)
            {
                double numer = 0.0;
                for (int t = 0; t < T; t++)
                    if (O[t] - 1 == k)
                        numer += gamma[t][j];
                B[j][k] = numer / denom;
                if (B[j][k] < MIN_PROB) B[j][k] = MIN_PROB;
            }

            double total = 0.0;
            for (int k = 0; k < M; k++)
                total += B[j][k];
            if (total < EPSILON) total = 1.0;
            for (int k = 0; k < M; k++)
                B[j][k] /= total;
        }

        cout << "Iteration " << iter + 1 << " : Log[P(O|λ)] = " << logP << endl;

        if (logP <= prevLogP + 1e-6)
            break;
        prevLogP = logP;
    }
}

// ============================================================================
// MAIN
// ============================================================================
int _tmain(int argc, _TCHAR* argv[])
{
    string modelFile, obsFile;
    cout << "Enter model file: ";
    cin >> modelFile;
    cout << "Enter observation sequence file: ";
    cin >> obsFile;

    vector<vector<double> > A, B;
    vector<double> Pi;
    vector<int> O;

    loadModel(modelFile, A, B, Pi);
    O = loadObservations(obsFile);

    cout << "\nRunning Baum-Welch with Log Scaling...\n";
    trainHMM(A, B, Pi, O);

    cout << scientific << setprecision(15);

    cout << "\nUpdated A Matrix:\n";
    for (int i = 0; i < (int)A.size(); i++)
    {
        for (int j = 0; j < (int)A[i].size(); j++)
            cout << setw(15) << A[i][j] << " ";
        cout << endl;
    }

    cout << "\nUpdated B Matrix:\n";
    for (int i = 0; i < (int)B.size(); i++)
    {
        for (int j = 0; j < (int)B[i].size(); j++)
            cout << setw(15) << B[i][j] << " ";
        cout << endl;
    }

    cout << "\nUpdated Pi Matrix:\n";
    for (int i = 0; i < (int)Pi.size(); i++)
        cout << setw(15) << Pi[i] << " ";
    cout << endl;

    return 0;
}
