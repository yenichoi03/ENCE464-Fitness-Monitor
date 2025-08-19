/*
 * Acceleration Manager
 * Matt Suter, Tim Preston-Marshall, Daniel Rabbidge
 * ENCE361 2022
 *
 * FitnessThur9-1
 */

#include "accl_read.h"
#include "accl_hal.h"


//********************************************************
// Constants and static vars
//********************************************************
static runningAverage_t* xAvg;
static runningAverage_t* yAvg;
static runningAverage_t* zAvg;


void initAccl(void)
{
    acclHalInit();

    xAvg=initRunningAverage(ACCL_BUFF_SIZE);
    yAvg=initRunningAverage(ACCL_BUFF_SIZE);
    zAvg=initRunningAverage(ACCL_BUFF_SIZE);
}

void getAcclData(int16_t* acceleration)
{
    int16_t acc[3];
    acclHalRead(acc);

    runningAverageAdd(xAvg, acc[0]);
    runningAverageAdd(yAvg, acc[1]);
    runningAverageAdd(zAvg, acc[2]);

    acceleration[0] = getRunningAverage(xAvg);
    acceleration[1] = getRunningAverage(yAvg);
    acceleration[2] = getRunningAverage(zAvg);
}
