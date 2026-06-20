
#include <stdlib.h>
#include <stdint.h>
#include<stdio.h>
#include "newtonKit.h"
#include <math.h>


//Compute the approximation using newton Interpolation technique
float newtonPolynom(float** points, uint8_t nombreDePoints, float x) {
    float* diffs = malloc(sizeof(float) * (nombreDePoints - 1));
    float* finaldiffs = malloc(sizeof(float) * (nombreDePoints - 1)); // Correct allocation size
    float result = points[0][1];
    float gather = 1;

    // Error checking for memory allocation
    if (diffs == NULL || finaldiffs == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // First differences (f[x_1] - f[x_0])
    for (uint8_t i = 0; i < nombreDePoints - 1; ++i) {
        diffs[i] = (points[i + 1][1] - points[i][1]) / (points[i + 1][0] - points[i][0]);
    }

    // Calculate the higher-order differences
    finaldiffs[0] = diffs[0];
    for (uint8_t k = 1; k < nombreDePoints - 1; ++k) {  // Adjust loop range to `nombreDePoints - 1`
        for (uint8_t j = 0; j < nombreDePoints - 1 - k; ++j) {
            diffs[j] = (diffs[j + 1] - diffs[j]) / (points[j + 1 + k][0] - points[j][0]);
        }
        finaldiffs[k] = diffs[0];
    }

    // Free the `diffs` array as it's no longer needed
    free(diffs);

    // Accumulate the Newton's polynomial result
    for (uint8_t k = 0; k < nombreDePoints - 1; ++k) {
        gather *= (x - points[k][0]);
        result += (finaldiffs[k] * gather);
    }

    // Free the `finaldiffs` array as it's no longer needed
    free(finaldiffs);

    return result;
}

// Calculate the mean of the y-values
float getMoyenne(float** points, uint8_t nombreDePoints) {
    float somme = 0;
    for (uint8_t k = 0; k < nombreDePoints; ++k) {
        somme += points[k][1];
    }
    return somme / nombreDePoints;
}

// Calculate the standard deviation or variance
float getEcart_type(float** points, uint8_t nombreDePoints, char param) {
    float sommeDeCarres = 0;
    float variance = 0;
    float ecart_type = 0;
    
    // Calculate sum of squared differences from the mean
    for (uint8_t k = 0; k < nombreDePoints; ++k) {
        sommeDeCarres += pow((points[k][1] - getMoyenne(points, nombreDePoints)) ,2);
    }
    
    // Calculate variance and standard deviation
    variance = sommeDeCarres / nombreDePoints;
    ecart_type = sqrt(variance);

    if (param == 'e') {
        return ecart_type;
    }

    return variance;
}
