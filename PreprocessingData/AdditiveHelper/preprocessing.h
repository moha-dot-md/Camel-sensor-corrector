#ifndef PreP
#define PreP
#define LINE 45
#define TEMPERATURE_THRESHOLD 50.0
#define HUMIDITY_THRESHOLD 80.0 
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>





typedef struct Data {
    float** data;
    uint8_t length;

} Data;

typedef struct arrayOne{
    float* data;
    uint8_t length;
} arrayOne;


uint8_t loadData(char*, FILE** );

arrayOne* gatherTemperature(char* ,FILE**);

arrayOne* gatherHumidity(char* ,FILE** );

arrayOne* gatherTime(char*,FILE**);

arrayOne* matZ(arrayOne*);

arrayOne* PrepareTemperature_Data(char* , FILE**);
arrayOne* PrepareHumidity_Data(char* , FILE**);
arrayOne* PrepareValide_Timestamps(char*, FILE**);



Data* timestamp_Temperature(char* filename , FILE** file);

Data* timestamp_Humidity(char* filename , FILE** file);

char wrongData(char* filename, FILE** file);







#endif