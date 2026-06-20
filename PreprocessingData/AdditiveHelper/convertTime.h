#ifndef CONVY

#define CONVY


typedef enum TimePartition {COOL_MOMENTS,HOTPARTS,BACKTO_COOL} TimePartition;


float convertTime_SHRUNK(int hours, int minutes);
char* convertTime_BACK(float shrunk_time);
#endif
