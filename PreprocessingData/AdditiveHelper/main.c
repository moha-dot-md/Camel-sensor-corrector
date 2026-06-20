#include <stdio.h>
#include "corrector.h"
#include "convertTime.h"
#include "preprocessing.h"
#include "linear_reg.h"
#include <string.h>
#include <stdlib.h>




int main(int argc, char* argv[])
{

if (argc>0 && argv[1]!=NULL)
{
   printf("Reading data from file: %s\n", argv[1]);
   int status = _PREPROCESS_DATA_(argv[1]);
   if (status==1)
    {
        printf("\nData preprocessing is done successfully. Check Data.txt file\n");
    }else
    {
        printf("There's an issue!\n");
        return 1;
    }


}else{
    perror("No file provided. Please provide a data file as an argument.\n");
    return 1;
}

return 0 ;
   
}