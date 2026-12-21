#include "adc.h"
#include "measure.h"

#define COLS 3  //2��ͨ�����ֱ�ɵ�������ѹ
#define ROWS 1  //ÿ��ͨ����8��������ƽ��ֵ
#define SAMPLE_LEN 200

rms_type AC_rms={0, 0, 0};
float AC_sample_mat[2][SAMPLE_LEN]={0};
float DC_sample_mat[SAMPLE_LEN]={0};
//��ʵ�ʵĵ�ѹ����ʵ��˲ʱֵ�������Ž�������
void calculate_rms(void)
{
    static uint32_t count=0;
    uint32_t temp=count %SAMPLE_LEN;
    count++;
    AC_sample_mat[0][temp]= get_AC_Vin(); //PA0
	AC_sample_mat[1][temp]= get_AC_Iin(); //PA1
	DC_sample_mat[temp]= get_DC_Vout();   //PA2
    if(SAMPLE_LEN-1==temp)
    {
    count=0;
    arm_rms_f32(AC_sample_mat[0], SAMPLE_LEN, &AC_rms.AC_Vin_rms);
    arm_rms_f32(AC_sample_mat[1], SAMPLE_LEN, &AC_rms.AC_Iin_rms);
    arm_mean_f32(DC_sample_mat, SAMPLE_LEN, &AC_rms.DC_Vout_rms);
    }
    
}



//�������ƽ��ֵ���ػ����ʵ�ʵ�ѹ˲ʱֵ
float get_AC_Vin(void)
{
    float temp=0;
    uint32_t sum=0;
    sum=AD_Value[0];
    temp=(float)sum/4095.0f*3.3f;
    return ((temp-1.67f)/0.71f)/0.4f/0.107f;//
}

//�������ƽ��ֵ���ػ����ʵ�ʵ���˲ʱֵ
float get_AC_Iin(void)
{
    float temp=0;
    uint32_t sum=0;
    sum+=AD_Value[1];
    temp=(float)sum/4095.0f*3.3f;
    return (temp-1.625f)*7.0;///(0.0375f*2.0f)
}

float get_DC_Vout(void)
{
    float temp=0;
    uint32_t sum=0;
    sum=AD_Value[2];
    temp=(float)sum/4095.0f*3.3f;
    return temp/0.041f-0.24f;
}

