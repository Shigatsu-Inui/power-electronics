

#include "pid_yyds.h"

 void PI_Init(Pi *pid,float Kp,float Ki,float max,float min)
 {
     pid->P=Kp;
     pid->I=Ki;
     pid->OutputMax=max;
     pid->OutputMin=min;
 }

 void PI_clc(Pi *pid)
 {
     pid->P=0;
     pid->I=0;
     pid->OutputMax=0;
     pid->OutputMin=0;
     pid->LastError=0;
     pid->Output=0;
 }
 float IncPIDCal(Pi *pid, float NowValue, float AimValue)     
{
	float iError;                       
	float cal;                          
	iError =AimValue -NowValue;        //目标值减实际值    
	cal = (pid->P * (iError-pid->LastError) )      //pi运算       
			+(pid->I * iError) ;     
	pid->LastError = iError;
    pid->Output+=cal;
    pid->Output = pid->Output > pid->OutputMax?pid->OutputMax:pid->Output;  //上限限幅
    pid->Output = pid->Output <pid->OutputMin?pid->OutputMin:pid->Output;   //下限限幅
	return pid->Output;                  

}

