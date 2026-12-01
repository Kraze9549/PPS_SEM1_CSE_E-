#include<stdio.h>
#include<string.h>

int main()
{
  char str[100];
  int i,lenght,flag=1;

  printf("Enter the String: ");
  gets(str);

  lenght=strlen(str);

  for(i=0;i<lenght/2;i++)
  {
    if(str[i]!= str[lenght-1-i])
    {
      flag=0;
      break;
    }
  }

  if(flag==1)
  printf("%s is Palindrome",str);
  else
  printf("%s is not a Palindrome",str);

  return 0;
}
