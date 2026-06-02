// 220101106_Assgn1.cpp
// Detects "YES" or "NO" using Energy + Zero Crossing Rate (ZCR) analysis.

#include "stdafx.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"

// ---------------- Parameters ----------------
#define SAMPLE_RATE 16000
#define FRAME_LEN 300
#define NOISE_FRAMES 10
#define MAX_BUFFER 70000

#define ENERGY_THRESHOLD 0.003
#define ZCR_THRESHOLD 0.12001

// ---------------- Unified Utility Function ----------------
double computeFeature(double *frame, int N, int featureType)
{
    if (featureType == 0)
    {
        // Energy
        double e = 0;
        for (int i = 0; i < N; i++)
            e += frame[i] * frame[i];
        return e / N;
    }
    else
    {
        // ZCR
        int zc = 0;
        for (int i = 1; i < N; i++)
        {
            if ((frame[i - 1] >= 0 && frame[i] < 0) ||
                (frame[i - 1] < 0 && frame[i] >= 0))
                zc++;
        }
        return (double)zc / N;
    }
}

// ---------------- Core Program ----------------
int _tmain(int argc, _TCHAR *argv[])
{
    char filename[256];
    printf("Enter input speech file (txt): ");
    if (scanf("%255s", filename) != 1)
        return -1;

    // Allocate buffers
    short *raw = (short *)malloc(MAX_BUFFER * sizeof(short));
    double *signal = (double *)malloc(MAX_BUFFER * sizeof(double));
    if (!raw || !signal)
    {
        fprintf(stderr, "Memory error\n");
        return -1;
    }

    // -------- Load Samples --------
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        fprintf(stderr, "Cannot open %s\n", filename);
        return -1;
    }

    char line[256];
    for (int i = 0; i < 5; i++)
        fgets(line, sizeof(line), fp); // skip header
    int total = 0, val;
    while (fscanf(fp, "%d", &val) == 1 && total < MAX_BUFFER)
    {
        if (val > 32767)
            val = 32767;
        if (val < -32768)
            val = -32768;
        raw[total++] = (short)val;
    }
    fclose(fp);
    if (total == 0)
    {
        fprintf(stderr, "No samples read\n");
        return -1;
    }
    printf("[1] Loaded %d samples\n", total);

    // -------- Preprocess (DC shift + Normalize) --------
    long long sum = 0;
    short maxAmp = 0;
    for (int i = 0; i < total; i++)
    {
        sum += raw[i];
        if (abs(raw[i]) > maxAmp)
            maxAmp = abs(raw[i]);
    }
    if (maxAmp == 0)
        maxAmp = 1;
    double dc = (double)sum / total;
    for (int i = 0; i < total; i++)
        signal[i] = (raw[i] - dc) / (double)maxAmp;

    int frameCount = total / FRAME_LEN;

    // -------- Noise Estimation --------
    double noiseE = 0, noiseZ = 0;
    for (int f = 0; f < NOISE_FRAMES; f++)
    {
        double *frame = &signal[f * FRAME_LEN];
        noiseE += computeFeature(frame, FRAME_LEN, 0);
        noiseZ += computeFeature(frame, FRAME_LEN, 1);
    }
    noiseE /= NOISE_FRAMES;
    noiseZ /= NOISE_FRAMES;

    double threshE = noiseE * 10;
    printf("[2] Noise stats: Energy=%.6f, ZCR=%.6f\n", noiseE, noiseZ);

    // -------- Boundary Detection --------
    int startFrame = NOISE_FRAMES, endFrame = frameCount - 1;
    for (int f = NOISE_FRAMES; f < frameCount; f++)
    {
        if (computeFeature(&signal[f * FRAME_LEN], FRAME_LEN, 0) > threshE)
        {
            startFrame = f;
            break;
        }
    }
    for (int f = frameCount - 1; f > startFrame; f--)
    {
        if (computeFeature(&signal[f * FRAME_LEN], FRAME_LEN, 0) > threshE)
        {
            endFrame = f;
            break;
        }
    }

    int startS = startFrame * FRAME_LEN;
    int endS = (endFrame + 1) * FRAME_LEN - 1;
    if (endS >= total)
        endS = total - 1;
    printf("[3] Word boundaries: start=%d, end=%d\n", startS, endS);

    // -------- Extract Segment --------
    int segCount = endS - startS + 1;
    double *seg = (double *)malloc(segCount * sizeof(double));
    if (!seg)
    {
        fprintf(stderr, "Memory error\n");
        return -1;
    }

    // Copy + normalize segment
    sum = 0;
    maxAmp = 0;
    for (int i = startS; i <= endS; i++)
    {
        sum += raw[i];
        if (abs(raw[i]) > maxAmp)
            maxAmp = abs(raw[i]);
    }
    if (maxAmp == 0)
        maxAmp = 1;
    dc = (double)sum / segCount;
    for (int i = 0; i < segCount; i++)
        seg[i] = (raw[startS + i] - dc) / (double)maxAmp;

    int segFrames = segCount / FRAME_LEN;
    if (segFrames == 0)
    {
        fprintf(stderr, "Too short segment\n");
        return -1;
    }
    printf("[4] Segmented word: %d samples (%d frames)\n", segCount, segFrames);

    // -------- Compute Features --------
    double avgE = 0, avgZ = 0;
    for (int f = 0; f < segFrames; f++)
    {
        avgE += computeFeature(&seg[f * FRAME_LEN], FRAME_LEN, 0);
        avgZ += computeFeature(&seg[f * FRAME_LEN], FRAME_LEN, 1);
    }
    avgE /= segFrames;
    avgZ /= segFrames;

    printf("[5] Avg Energy=%.6f, Avg ZCR=%.6f\n", avgE, avgZ);

    // -------- Decision --------
    if (avgE > ENERGY_THRESHOLD && avgZ >= ZCR_THRESHOLD)
        printf("[6] Classified as: YES\n");
    else if (avgE > ENERGY_THRESHOLD && avgZ < ZCR_THRESHOLD)
        printf("[6] Classified as: NO\n");
    else
        printf("[6] Uncertain (near noise)\n");

    // Cleanup
    free(raw);
    free(signal);
    free(seg);

    return 0;
}
