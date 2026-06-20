#Instead of computing mean  +  k * ecart_type 
We can compare the difference between a value and its neighborgh 


**Old approach**: 
    I am currently working on data preprocessing for temperature values and humidity captured by DHT11 sensor, now I wanted to : correct data when it is missing or has a bizarre value like negative or very huge value. My approch was to collect like 10 data from different time stamps like 9:00 AM ; 12:30 PM all the way to 17:00 PM and then compute the mean and the **Ecart_type if it is done, then I compare newly gotten values**, and if a value is less than (the mean * k* ecart_type) we correct it by newton interpolation, but I wonder can the temperature variation be modelised as a mathematical function, because I am afraid that the interpolation can be incorrect by increase the temperature at 4:00 AM because in the (x,y) point x is the timestamp converted into minutes and divided by 1200 to get small values of time otherwise it will be just huge int of the microcontroller while I am trying to save resources. Anyway I think perhaps the interpolation can process like this : if the x is bigger, the value can be bigger, But I have thought about dividing 24h like from 12:00AM to 11:00 PM the temperature is quite low I call this partition as an enum called 'COOLMOMENTS' from 2:00 PM to 16:00 PM the temperature is kind of HIGH so I call this partition 'HOTPARTS' and from 6:00PM to 12:PM we have a decrease in the temperature so I called it 'BACKTOCOOL'. This technique is mostly for the temperature, but I thought the humidity and temperature are related I mean if the humidy increases that means the temperature may increase to I guess. I am using C language to code it and I have done it my question is : Is this a good approach ?
    
```C

if (getMoyenne(points,nombreDePoints) + k * getEcart_type(points,nombreDePOints)  < value)
    correctValue(value);
```