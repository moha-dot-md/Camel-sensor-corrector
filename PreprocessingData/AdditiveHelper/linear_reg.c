
#include <stdlib.h>
#include <stdio.h>
#include "preprocessing.h"
#include "math.h"
#define min(a,b) ((a)<(b) ? (b) : (a))
float getMoyenne(arrayOne* data) {
    float somme = 0;
    
    for (uint8_t k = 0; k < data->length; ++k) 
        somme += data->data[k];
    
    return somme / (data->length);
}


float getEcart_type(arrayOne* data, char param)
{
    float variance = 0;
    float ecart_type = 0;
    float* echantillon = data->data;
    float moyenne = getMoyenne(data);
    float sommeDeCarres = 0;
    uint8_t length =data->length;


    for (uint8_t k=0 ; k<length; ++k)
       sommeDeCarres+= pow((echantillon[k] - moyenne) , 2);
    
    variance = (1.0/(length - 1))*(sommeDeCarres);

    ecart_type = sqrt(variance);
    
    if(param=='e')
    {
        return ecart_type;
    }

    if (param=='v')
    {
        return variance;
    }
}


float getCovariance(arrayOne* dataA, arrayOne* dataB)
{
    uint8_t length = 0;
    float somme = 0;
    if (dataA->length==dataB->length)
        length=dataA->length;
    else
        length = min(dataA->length , dataB->length);

    float* echantillonA = dataA->data;
    float* echantillonB = dataB->data;
    float moyenneA = getMoyenne(dataA);
    float moyenneB = getMoyenne(dataB);

    
    for (uint8_t k=0 ; k<length ; ++k)
        somme+=(echantillonA[k] - moyenneA) * (echantillonB[k] - moyenneB);

    return (somme/(length-1));
    
}



float s_linReg(arrayOne* X,arrayOne* Y,float targetValue) {

    float a = getCovariance(X,Y) / getEcart_type(X,'v');
    float b = getMoyenne(Y) - a*(getMoyenne(X));

    float y_approx = a*(targetValue) + b;
    return y_approx;

}


