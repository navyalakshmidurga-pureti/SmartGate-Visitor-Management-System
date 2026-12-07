#include<string.h>
#include "database.h"
const char *ids[10]=
{
"1001","1002","1003","1004","1005",
"1006","1007","1008","1009","1010"
};
const char password[]="3333";
int Check_ID(char *id)
{
int i;
for(i=0;i<10;i++)
{
if(strcmp(id,ids[i])==0)
return 1;
}
return 0;
}
int Check_Password(char *pass)
{
if(strcmp(pass,password)==0)
	return 1;
return 0;
}
