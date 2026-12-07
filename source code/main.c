#include<LPC21xx.h>
#include "delay.h"
#include "lcd.h"
#include "keypad.h"
#include "gpio.h"
#include "rtc.h"
#include "uart.h"
#include "database.h"
#include "visitor.h"
#include "interrupt.h"
#include "admin.h"

int main(void)
{
char id[5];
char ch;
int i;
RTC_TIME t;
/*intialize all modules*/
LCD_Init();
UART0_Init();
GPIO_Init();
Keypad_Init();
RTC_Init();
Visitor_Init();
EINT1_Init();
LCD_Clear();
LCD_string("SMARTGATE READY");
UART0_TxString("SMARTGATE READY\r\n");
delay_ms(1000);
while(1)
{
/*administrator request*/
if(admin_request==1)
{
admin_request=0;
Admin_Menu();
LCD_Clear();
}
/*display RTC and occupancy*/
RTC_Read(&t);
LCD_Clear();
LCD_string("TIME:");
LCD_Data('0'+t.hour/10);
LCD_Data('0'+t.hour%10);
LCD_Data(':');
LCD_Data('0'+t.min/10);
LCD_Data('0'+t.min%10);
LCD_Data(':');
LCD_Data('0'+t.sec/10);
LCD_Data('0'+t.sec%10);
LCD_Goto(1,0);

 //LCD_string("DATE:");
LCD_Data('0'+t.day/10);
LCD_Data('0'+t.day%10);
LCD_Data('/');
LCD_Data('0'+t.month/10);
LCD_Data('0'+t.month%10);
LCD_Data('/');
LCD_Data('0'+(t.year/1000)%10);
LCD_Data('0'+(t.year/100)%10);
LCD_Data('0'+(t.year/10)%10);
LCD_Data('0'+t.year%10);

LCD_string(" V:");
LCD_Data('0'+Get_Occupancy()/10);
LCD_Data('0'+Get_Occupancy()%10);
delay_ms(3000);


/*visitor ID input*/
LCD_Clear();
LCD_string("ENTER VISITOR ID");
LCD_Goto(1,0);
i=0;
while(i<4)
{
ch=Keypad_GetKey();
if(ch>='0'&& ch<='9')
{
id[i]=ch;
LCD_Data(ch);
i++;
}
if(ch=='*')
{
i=0;
LCD_Goto(1,0);
LCD_string("            ");
LCD_Goto(1,0);
}
if(admin_request)
break;
}
if(admin_request)
continue;
id[4]='\0';
/*validate visitor ID*/
if(Check_ID(id)==0)
{
LCD_Clear();
LCD_string("INVALID ID");
LCD_Goto(1,0);
LCD_string("ACCESS DENIED");
UART0_TxString("UNAUTHORIZED ID=");
UART0_TxString(id);
UART0_TxString("\r\n");
delay_ms(1500);
continue;
}
LCD_Clear();
LCD_string("ID AUTHORIZED");
LCD_Goto(1,0);
LCD_string("SW1 IN SW2 OUT");
/*WAIT FOR ENTRY OR EXIT*/
while(!EntryPressed()&&!ExitPressed()&&!admin_request);
if(admin_request)
continue;
delay_ms(30);
if(EntryPressed())
{
while(EntryPressed());
Visitor_Entry(id);
}
else if(ExitPressed())
{
while(ExitPressed());
Visitor_Exit(id);
}
delay_ms(1500);
/*display RTC and occupancy*/
RTC_Read(&t);
LCD_Clear();
LCD_string("TIME:");
LCD_Data('0'+t.hour/10);
LCD_Data('0'+t.hour%10);
LCD_Data(':');
LCD_Data('0'+t.min/10);
LCD_Data('0'+t.min%10);
LCD_Data(':');
LCD_Data('0'+t.sec/10);
LCD_Data('0'+t.sec%10);
LCD_Goto(1,0);

//LCD_string("DATE:");
LCD_Data('0'+t.day/10);
LCD_Data('0'+t.day%10);
LCD_Data('/');
LCD_Data('0'+t.month/10);
LCD_Data('0'+t.month%10);
LCD_Data('/');
LCD_Data('0'+(t.year/1000)%10);
LCD_Data('0'+(t.year/100)%10);
LCD_Data('0'+(t.year/10)%10);
LCD_Data('0'+t.year%10);

LCD_string(" V:");
LCD_Data('0'+Get_Occupancy()/10);
LCD_Data('0'+Get_Occupancy()%10);
delay_ms(3000);
}
}
