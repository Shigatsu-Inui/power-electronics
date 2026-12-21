#include "notchfilter.h"

void NotchFilter_Init(NotchFilter *notch, float Q, float wc, float ts)
{
    notch->Q=Q;
    notch->wc=wc;
    notch->ts=ts;
    
    notch->k= 2.0f / ts;
    notch->b0= notch->k * notch->k + wc * wc;
    notch->b1= 2 * (  wc * wc - notch->k * notch->k);
    notch->b2= notch->k * notch->k +wc * wc;
    notch->a0= notch->k * notch->k + Q * notch->k + wc * wc;
    notch->a1= 2 * (wc * wc - notch->k * notch->k);
    notch->a2= notch->k * notch->k - Q * notch->k + wc * wc; 
    
    notch->output=0;
  
    notch->Xkt=0;
    notch->Xkt1=0;
    notch->Xkt2=0;
}
void NotchFilter_Next(NotchFilter *notch, float Ykt)
{
    notch->Xkt=(Ykt - notch->a1 * notch->Xkt1 - notch->a2 * notch->Xkt2)/notch->a0;
    
    notch->output=notch->b0 * notch->Xkt + notch->b1 * notch->Xkt1 + notch->b2 * notch->Xkt2;
    
    notch->Xkt2=notch->Xkt1;
    notch->Xkt1=notch->Xkt;
}
float NotchFilter_GetOutput(NotchFilter *notch)
{
    return notch->output;
}
