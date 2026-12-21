#ifndef __MEASURE_H
#define __MEASURE_H
#include "stm32g4xx_hal.h"
#include "arm_math.h"
typedef struct _AC_RMS
{
    float AC_Vin_rms;
    float AC_Iin_rms;
    float DC_Vout_rms;
} rms_type;
extern rms_type AC_rms;
float get_AC_Vin(void);
float get_AC_Iin(void);
float get_DC_Vout(void);
void calculate_rms(void);
#endif
