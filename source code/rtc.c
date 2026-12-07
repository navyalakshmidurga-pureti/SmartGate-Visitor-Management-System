#include<LPC21xx.h>
#include "rtc.h"
void RTC_Init(void)
{
CCR=0X00;
CCR=(1<<4);
CCR=(1<<4)|1;
}
void RTC_Read(RTC_TIME *t)
{
t->sec=SEC;
t->min=MIN;
t->hour=HOUR;
t->day=DOM;
t->month=MONTH;
t->year=YEAR;
}
void RTC_Set(RTC_TIME *t)
{
CCR=(1<<4);
SEC=t->sec;
MIN=t->min;
HOUR=t->hour;
DOM=t->day;
MONTH=t->month;
YEAR=t->year;
CCR=(1<<4)|1;
}
int RTC_Valid(RTC_TIME *t)
{
if(t->sec>59||t->min>59)
	return 0;
if(t->hour>23)
	return 0;
if(t->month<1||t->month>12)
	return 0;
if(t->day<1||t->day>31)
	return 0;
if(t->year<2000||t->year>2099)
	return 0;
return 1;
}


