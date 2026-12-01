#include<stdio.h>
#include<string.h>
int main()
{
  char str[100];
  int lenght;

  printf("Enter the String: ");
  gets(str);

  lenght=strlen(str);

  printf("String lenght is : %d",lenght);

 return 0;
}
