#ifndef __MY_PR_H
#define __MY_PR_H
#include "arm_math.h"
//ÐéÄâ×è¿¹
typedef struct virtual_Z
{
float R;
float L;
float Ts;
float b0;
float b1;
float last_i;
float last_v;
float max;
float min;

}virtualZ;

void virtual_init(virtualZ*z,float R,float L,float Ts,float max,float min);
float virtual_count(virtualZ*z,float I_out);
void virtual_reset(virtualZ*z);

//pr¿ØÖÆ
typedef struct qpr{
    float w0, wc;
    float kr, kp;
    float ts;
    float hLimit, lLimit;
    float temp;
    float A0, A1, A2, B0, B1, B2;
    float error_1, error_2;
    float vo, vo_1, vo_2;

} QPRController;
void QPRController_Init(QPRController *qpr, float w0, float wc, float kr, float kp, float hLimit, float lLimit, float ts);
void QPRController_Next(QPRController *qpr, float error);
float QPRController_GetOutput(QPRController *qpr);
#endif
