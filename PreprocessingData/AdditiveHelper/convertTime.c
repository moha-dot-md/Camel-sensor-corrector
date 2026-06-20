#include "convertTime.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

float convertTime_SHRUNK( int hours , int minutes)
{
    minutes+=hours*60;
    float shrinker = 255;
    return  minutes/shrinker;
}

char* convertTime_BACK(float shrunk_time) {
    int total_minutes = (int)(shrunk_time * 255);
    int hours = total_minutes / 60;
    int minutes = total_minutes % 60;

    // Allocate memory for "HH:MM" (5 chars) + 1 for null terminator
    char* time_str = malloc(6);
    if (time_str == NULL) {
        perror("Memory allocation failed");
        exit(1);
    }

    sprintf(time_str, "%d:%d", hours, minutes); // Format HH:MM
    return time_str;
}
