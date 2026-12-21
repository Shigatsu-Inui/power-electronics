#ifndef _ALG_PID_H
#define _ALG_PID_H


typedef struct PI_
{
    float P;             //kp
    float I;             //ki
    float OutputMax;     //输出上限幅
    float OutputMin;     //输出下限幅
    float LastError;     //最后误差
    float Output;        //输出 
}Pi;
void PI_Init(Pi *pid,float Kp,float Ki,float max,float min);
float IncPIDCal(Pi *pid, float NowValue, float AimValue);
void PI_clc(Pi *pid);
#endif


