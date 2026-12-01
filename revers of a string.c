#include<stdio.h>
#include<string.h>
int main()
{
  char str[100],temp;
  int i,lenght;

  printf("Enter a String: ");
  gets(str);

  lenght=strlen(str);

  for(i=0;i<lenght/2;i++)
  {
    temp=str[i];
    str[i]=str[lenght-1-i];
    str[lenght-1-i]= temp;
  }

  printf("Reverse of String: %s",str);

  return 0;
}
