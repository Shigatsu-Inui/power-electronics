#include "my_pr.h"

// 初始化 PR 控制器参数

void QPRController_Init(QPRController *qpr, float w0, float wc, float kr, float kp, float hLimit, float lLimit, float ts) {
    qpr->w0 = w0;
    qpr->wc = wc;
    qpr->kr = kr;
    qpr->kp = kp;
    qpr->ts = ts;
    qpr->hLimit = hLimit;
    qpr->lLimit = lLimit;

    qpr->temp = 4 / ts / ts + 4 * wc / ts + w0 * w0;
    qpr->B0 = (4 * kp / ts / ts + 4 * wc * (kp + kr) / ts + kp * w0 * w0) / qpr->temp;
    qpr->B1 = (-8 * kp / ts / ts + 2 * kp * w0 * w0) / qpr->temp;
    qpr->B2 = (4 * kp / ts / ts - 4 * wc / ts * (kp + kr) + kp * w0 * w0) / qpr->temp;
    qpr->A1 = (-8 / ts / ts + 2 * w0 * w0) / qpr->temp;
    qpr->A2 = (4 / ts / ts - 4 * wc / ts + w0 * w0) / qpr->temp;

    qpr->vo = 0;
    qpr->vo_1 = 0;
    qpr->vo_2 = 0;

    qpr->error_1 = 0;
    qpr->error_2 = 0;
}

void QPRController_Next(QPRController *qpr, float error) {
    qpr->vo = -qpr->A1 * qpr->vo_1 - qpr->A2 * qpr->vo_2 + qpr->B0 * error + qpr->B1 * qpr->error_1 + qpr->B2 * qpr->error_2;
    
	//qpr->vo =   qpr->B0 * error + qpr->B1 * qpr->error_1 + qpr->B2 * qpr->error_2;

	
	  if (!isfinite(qpr->vo)) {
        // 如果计算结果无效，重置为上一次有效值
        qpr->vo = qpr->vo_1;
    }
	
	
	// update and store
    qpr->vo_2 = qpr->vo_1;
    qpr->vo_1 = qpr->vo;
    qpr->error_2 = qpr->error_1;
    qpr->error_1 = error;
    if (qpr->vo > qpr->hLimit)
        qpr->vo = qpr->hLimit;
    else if (qpr->vo < qpr->lLimit)
        qpr->vo = qpr->lLimit;
}


float QPRController_GetOutput(QPRController *qpr) {
    return qpr->vo;
}

//虚拟阻抗初始化
void virtual_init(virtualZ*z,float R,float L,float Ts,float max,float min)
{
z->R=R;
z->L=L;
z->Ts=Ts;

z->b0=R+(2.0f*L)/Ts;
z->b1=R-(2.0f*L)/Ts;

z->last_i=0.0f;
z->last_v=0.0f;
z->max=max;
z->min=min;
}
//虚拟阻抗计算
float virtual_count(virtualZ*z,float I_out)
{
    float v_current=z->b0*I_out+z->b1*z->last_i-z->last_v;
    if(v_current>z->max)v_current=z->max;
    else if(v_current<z->min)v_current=z->min;
    z->last_i=I_out;
    z->last_v=v_current;
    
    return v_current;
}
//虚拟阻抗复位
void virtual_reset(virtualZ*z)
{
z->last_i=0.0f;
z->last_v=0.0f;
}
