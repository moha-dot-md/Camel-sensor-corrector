#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "convertTime.h"
#include "linear_reg.h"
#include "preprocessing.h"



#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a,b) ((a) > (b) ? (a) : (b))

uint8_t loadData(char* filename, FILE** file) 
{
    printf("\nLoading file...\n");
    (*file) = fopen(filename, "r");
    if ((*file) == NULL) {
        perror("Error opening file");
        exit(1); 
    }
    
    printf("Loaded: %s\n", filename);
    uint8_t length = 0;
    char currentLine[LINE];
    while (fgets(currentLine, LINE, (*file))) {
        ++length;
    }
    rewind(*file);
    fgets(currentLine,LINE,*file);
    length = (length - 1); 
    return length;
}



arrayOne* gatherTime(char* filename, FILE** file)
{
    printf("Computing...\n");
    float time;
    uint8_t hours = 0;
    uint8_t minutes = 0;
    uint8_t length = loadData(filename, file);
    uint8_t position = 0;

    char currentLine[LINE];
    arrayOne* data = malloc(sizeof(arrayOne));
    float* times = malloc(sizeof(float) * length);
    
    if (times == NULL || length <= 0) {
        perror("Allocation failed for times!");
        exit(1);
    }


    for (uint8_t k = 0; k < length; ++k) {
        if (fgets(currentLine, LINE, *file) == NULL) break; 
        currentLine[strcspn(currentLine, "\n")] = '\0';

        char* strTime = strtok(currentLine, ";");
        char* strTemp = strtok(NULL, ";");
        char* strHum = strtok(NULL, ";");

        if (strTime != NULL && strTemp != NULL && strHum != NULL) {
            char* strHours = strtok(strTime, ":");
            char* strMinutes = strtok(NULL, "");

            hours = atoi(strHours);
            minutes = atoi(strMinutes);

            time = convertTime_SHRUNK(hours, minutes);

            float tempValue = atof(strTemp);
            float humValue = atof(strHum);

            if (isnan(tempValue) || isnan(humValue) || 
                tempValue >= TEMPERATURE_THRESHOLD || tempValue <= 0 ||
                humValue >= HUMIDITY_THRESHOLD || humValue <= 0) 
                continue;

            times[position] = time;
            position++;
        }
    }

    fclose(*file);     
    data->data = times;
    data->length = position;
    printf("Done.\n");

    return data;
}


char wrongData(char* filename, FILE** file) {
    float time;
    float justBefore;
    float former_temp = 0;
    float former_hum = 0;
    float temp_value = 0;
    float hum_value = 0;

    uint8_t hours = 0;
    uint8_t minutes = 0;
    uint8_t length = loadData(filename, file);
    uint8_t position = 0;

    char currentLine[LINE];
    char errorline[LINE];

    float badTimes[length];
    uint8_t badCount = 0;

    FILE* errorFile = fopen("wrongValues.txt", "w"); 
    if (!errorFile) {
        perror("Error opening wrongValues.txt");
        return -1;
    }

    printf("Starting wrongData() processing...\n");

    for (uint8_t k = 0; k < length; ++k) {
        if (fgets(currentLine, LINE, *file) == NULL) break;

        currentLine[strcspn(currentLine, "\n")] = '\0';
        char* strTime = strtok(currentLine, ";");
        char* strTemp = strtok(NULL, ";");
        char* strHum = strtok(NULL, ";");

        if (strTime != NULL && strTemp != NULL && strHum != NULL) {
            char* strHours = strtok(strTime, ":");
            char* strMinutes = strtok(NULL, ":");

            if (strHours == NULL || strMinutes == NULL) continue;

            hours = atoi(strHours);
            minutes = atoi(strMinutes);
            
            justBefore = time;
            time = convertTime_SHRUNK(hours, minutes);

            former_hum = hum_value;
            former_temp = temp_value;

            temp_value = atof(strTemp);
            hum_value = atof(strHum);

            bool isBad = isnan(temp_value) || isnan(hum_value) || 
                         temp_value >= TEMPERATURE_THRESHOLD || temp_value <= 0 ||
                         hum_value >= HUMIDITY_THRESHOLD || hum_value <= 0;

            bool isAbruptChange = (k >= 1) && 
                                  (fabs(time - justBefore) <= convertTime_SHRUNK(2, 30)) && 
                                  (fabs(temp_value - former_temp) >= 2 || fabs(hum_value - former_hum) >= 5);

            bool isDuplicate = false;
            for (uint8_t i = 0; i < badCount; i++) {
                if (badTimes[i]==time) {
                    isDuplicate = true;
                    break;
                }
            }

            if ((isBad || isAbruptChange) && !isDuplicate) {
                printf("Bad data found: %s;%s;%s\n", convertTime_BACK(time), strTemp, strHum);
                fprintf(errorFile, "%s;%s;%s\n", convertTime_BACK(time), strTemp, strHum);
                badTimes[badCount++] = time;
            }
        }
    }

    fclose(*file);
    fclose(errorFile);

    printf("wrongData() finished.\n");
    return 1;
}





arrayOne* gatherTemperature(char* filename ,FILE** file)
{

printf("Computing...");
float temperature = 0;
uint8_t length = loadData(filename,file);
uint8_t position=0;
char currentLine[LINE];

arrayOne* data = malloc(sizeof(arrayOne));

float* temperatures = malloc(sizeof(float) * length);
if (temperatures==NULL || length<=0)
    {
        perror("Allocation failed for temperatures!");
        exit(1);
    }

for (uint8_t k=0 ;k<length ;++k)
{
fgets(currentLine,LINE,*file);
currentLine[strcspn(currentLine,"\n")] = '\0';
char* strTime = strtok(currentLine,";");
char* strTemp = strtok(NULL,";");
char* strHum = strtok(NULL,";");

if(strTemp!=NULL && strHum!=NULL)
{
temperature = atof(strTemp);
float humidity = atof(strHum);
if (temperature>=TEMPERATURE_THRESHOLD || temperature<=0 ||
    isnan(temperature) || 
    humidity<=0 || humidity>=HUMIDITY_THRESHOLD || isnan(humidity)
    )
    continue;

temperatures[position] = temperature;
position+=1;
}
}
data->data = temperatures;
data->length = position;
printf("\nDone.");
fclose(*file);
return data;
}



arrayOne* gatherHumidity(char* filename, FILE** file)
{
 float humidity = 0;
 float time = 0;
 arrayOne* data = malloc(sizeof(arrayOne));

 char currentLine[LINE];
 uint8_t length = loadData(filename,file);
 uint8_t position = 0;

 float* humidities = malloc(sizeof(float) * length);

 if (humidities==NULL || length<=0)
    {
        perror("Allocation failed for humidities!");
        exit(1);
    }

 printf("Computing...");
 for (uint8_t k=0 ; k<length ;++k)
 {  
    fgets(currentLine,LINE,*file);
    currentLine[strcspn(currentLine,"\n")] = '\0';
    char* strTime = strtok(currentLine,";");
    char* strTemp = strtok(NULL,";");
    char* strHumidity =strtok(NULL,";");

if(strHumidity!=NULL && strTemp!=NULL)
{
 humidity = atof(strHumidity);
 float temperature = atof(strTemp);
 
if (temperature>=TEMPERATURE_THRESHOLD || temperature<=0 || isnan(temperature) || humidity<=0 || 
    humidity>=HUMIDITY_THRESHOLD || isnan(humidity)
    )
    continue;
 
 humidities[position] = humidity;
 position+=1;
}   
}
data->data = humidities;
data->length = position;
printf("\nDone");
fclose((*file));
return data;
}


Data* timestamp_Temperature(char* filename , FILE** file)
{
    arrayOne* times = gatherTime(filename,file);
    arrayOne* temps = gatherTemperature(filename,file);
    arrayOne* humidities = gatherHumidity(filename,file);

    uint8_t valid_count = 0;

    Data* DATA = malloc(sizeof(Data));

    if (DATA==NULL)
    {
        perror("Allocation failed for timestamping temp!");
        exit(1);
    }
    float length = 0;

    if (times->length==temps->length)
         length = times->length;
    else
        length =min(times->length,temps->length);
    

    float* dataTime = times->data;
    float* datatemperature = temps->data;
    float* dataHum = humidities->data;

    float** time_temperature = malloc(sizeof(float*) * length);

    if (time_temperature == NULL || length<=0)
    {
        perror("Allocation failed for time_temperature!");
        exit(1);
    }

    for (uint8_t k=0 ; k < length ;++k)
    {
        time_temperature[k] = malloc(sizeof(float) * 2);    
        if(time_temperature[k]==NULL)
        {    
            perror("Allocation failed!");
            exit(1);
        }
    }
    for (uint8_t k=0 ; k<length ; ++k)
    {

        if(k>=1)
        {
            bool isAbruptChange = (fabs(dataTime[k-1] - dataTime[k])<=convertTime_SHRUNK(2,30) 
            && (fabs(dataHum[k] - dataHum[k-1])>=5 || 
                fabs(datatemperature[k] - datatemperature[k-1])>=2));

            if (isAbruptChange)
            continue;


        }

        time_temperature[valid_count][0] = dataTime[k];
        time_temperature[valid_count][1] = datatemperature[k];
        valid_count++;
    }

    
    DATA->length = valid_count;
    DATA->data = time_temperature;
    return DATA;
    }
    

Data* timestamp_Humidity(char* filename , FILE** file)
{
    arrayOne* times = gatherTime(filename,file);
    arrayOne* humidities = gatherHumidity(filename,file);
    arrayOne* temps = gatherTemperature(filename,file);   
    
    Data* DATA = malloc(sizeof(Data));
    if (DATA==NULL)
    {
        perror("Allocation failed");
        exit(1);
    }

    float length = 0;
    uint8_t valid_count=0;

    if(times->length == humidities->length)
        length = times->length;
    else
        length= min(times->length,humidities->length);

    float* dataTime = times->data;
    float* dataHumidity = humidities->data;
    float* dataTemp = temps->data;

    float** time_humidity = malloc(sizeof(float*) * length);

    if (time_humidity==NULL || length<=0)
    {
        perror("Allocation failed!");
        exit(1);
    }

    for (uint8_t k=0 ; k < length ;++k)
    {
        time_humidity[k] = malloc(sizeof(float) * 2);    
        if (time_humidity[k]==NULL)
        {
            perror("Allocation failed!");
            exit(1);
        }
    }

    for (uint8_t k=0 ; k<length ; ++k)
    {

       if (k>=1)
       {
            bool isAbruptChange = (fabs(dataTime[k-1] - dataTime[k])<=convertTime_SHRUNK(2,30) 
            && (fabs(dataHumidity[k] - dataHumidity[k-1])>=5 || 
                fabs(dataTemp[k] - dataTemp[k-1])>=2));

            if (isAbruptChange)
                continue;

       }
       
        time_humidity[valid_count][0] = dataTime[k];
        time_humidity[valid_count][1] = dataHumidity[k];
        valid_count++;
       
    }
    DATA->length = valid_count;
    DATA->data = time_humidity;     
    return DATA;
    }




arrayOne* PrepareTemperature_Data(char* filename,FILE** file)
{   
    arrayOne* FINALDATA = malloc(sizeof(arrayOne));
    Data* DATA = timestamp_Temperature(filename,file);


    float** data = DATA->data;
    uint8_t length = DATA->length;
    
    float* finalData = malloc(sizeof(float) * length);
    
    if (finalData==NULL || length<=0)
    {
        perror("Allocation failed for finalData");
        exit(1);
    }
    
    for (uint8_t k=0 ; k<length ; ++k)
      finalData[k]=data[k][1];

    FINALDATA->length = length;
    FINALDATA->data = finalData;
    return FINALDATA;
  }
    
    
    


arrayOne* PrepareHumidity_Data (char* filename, FILE** file)
{
    arrayOne* FINALDATA = malloc(sizeof(arrayOne));
    Data* DATA = timestamp_Humidity(filename,file);

    float** data =  DATA->data;
    uint8_t length = DATA->length;
  
   
    float* finalData = malloc(sizeof(float) * length);
    
    if (finalData==NULL || length<=0)
    {
        perror("Allocation failed");
        exit(1);
    }

    for (uint8_t k=0 ; k<length ; ++k)
        finalData[k]=data[k][1];
    


    FINALDATA->data = finalData;
    FINALDATA->length = length;
    return FINALDATA;

}


arrayOne* PrepareValide_Timestamps(char* filename, FILE** file)
{

    Data* TS =  timestamp_Humidity(filename,file);
    float** data = TS->data;
    uint8_t length = TS->length;

    float* vts = malloc(sizeof(float) * length);
    if (vts==NULL || length<=0)
    {
        perror("Allocation failed for vts or length is not valid");
        exit(1);
    }

    arrayOne* valideTimeStamps = malloc(sizeof(arrayOne));

    if (valideTimeStamps==NULL)
    {
        perror("Allocation failed for VTS");
        exit(1);
    }
    

    for(uint8_t  k=0 ; k<length ; ++k)
        vts[k] = data[k][0];

    valideTimeStamps->data = vts;
    valideTimeStamps->length = length;
    return valideTimeStamps;
}





arrayOne* matZ(arrayOne* DATA)
{
    arrayOne* FINALDATA = malloc(sizeof(arrayOne));
    uint8_t length = DATA->length;
    float* data = DATA->data;

    float moyenne = getMoyenne(DATA);
    float ecart_type = getEcart_type(DATA,'e');

    float* Z = malloc(sizeof(float) * length);
    if (Z==NULL || length<=0)
    {   perror("Allocation failed for Z!");
        exit(1);
    }
    for (uint8_t k = 0 ; k<length ;++k)
    {
        Z[k] = (data[k] - moyenne)/ecart_type;
    }
    FINALDATA->length = length;
    FINALDATA->data = Z;
    return FINALDATA;
}