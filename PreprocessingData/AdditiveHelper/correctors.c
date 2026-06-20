#include "corrector.h"
#include "preprocessing.h"
#include "linear_reg.h"
#include "convertTime.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>






char _PREPROCESS_DATA_(char* dataFile) {
    FILE** file = malloc(sizeof(FILE));

    char dat_ = wrongData(dataFile, file);

    FILE* finalData = fopen(finalDataFile, "w");

    if (!finalData) {
        printf("Error opening final data file!\n");
        return -1;
    }

    FILE* errorFile = (dat_ == 1) ? fopen(wrongDataFile, "r") : NULL;
    if (!errorFile) {
        printf("Error: Could not open wrongValues.txt for reading!\n");
        fclose(finalData);
        return -1;
    }

    arrayOne* times = PrepareValide_Timestamps(dataFile, file);

    arrayOne* temps = PrepareTemperature_Data(dataFile, file);
    arrayOne* hums = PrepareHumidity_Data(dataFile, file);

    Data* data1 = timestamp_Humidity(dataFile, file);
    Data* data2 = timestamp_Temperature(dataFile, file);

    if (data1 == NULL || data2 == NULL || data1->length <= 0 || data2->length <= 0) {
        printf("Error: Timestamp functions returned invalid data.\n");
        return -1;
    }

    float** T_hum = data1->data;
    float** T_temp = data2->data;

    if (T_hum == NULL || T_temp == NULL) {
        printf("Error: No valid data within timestamp functions.\n");
        return -1;
    }

    uint8_t length = data1->length;
    for (uint8_t k = 0; k < length; ++k) {
        if (data1->data[k][0] == data2->data[k][0]) {
            fprintf(finalData, "%s;%f;%f\n", convertTime_BACK(data1->data[k][0]),
                    data2->data[k][1], data1->data[k][1]);
        }
    }

    char errorLine[LINE];
    float timestamp;
    float corrected_temp;
    float corrected_humidity;

    printf("Processing wrongValues.txt...\n");

    while (fgets(errorLine, LINE, errorFile)) {
        errorLine[strcspn(errorLine, "\n")] = '\0';

        char* strTime = strtok(errorLine, ";");
        char* strHours = strtok(strTime, ":");
        char* strMinutes = strtok(NULL, ":");

        if (!strHours || !strMinutes) continue;

        int hours = atoi(strHours);
        int minutes = atoi(strMinutes);
        timestamp = convertTime_SHRUNK(hours, minutes);

        corrected_temp = s_linReg(times, temps, timestamp);
        corrected_humidity = s_linReg(times, hums, timestamp);

        printf("Correcting data for timestamp %s to: Temp=%f, Humidity=%f\n",
               convertTime_BACK(timestamp), corrected_temp, corrected_humidity);

        fprintf(finalData, "%s;%f;%f\n", convertTime_BACK(timestamp), corrected_temp, corrected_humidity);
    }

    fclose(errorFile);
    fclose(finalData);
    free(file);

    printf("_PREPROCESS_DATA_ completed successfully.\n");
    return 1;
}

  
    





