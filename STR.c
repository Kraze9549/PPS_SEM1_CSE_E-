#include <stdio.h>
#include <string.h>
int main()
{
char str1[100],str2[100];
char *s1, *s2;
printf("Enter 1st string: ");
gets(str1);
printf("Enter 2nd string: ");
gets(str2);

s1 = str1;
s2 = str2;
while (*s1 != '\0')
s1++;
while (*s2 != '\0')
{
*s1 = *s2;
s1++;
s2++;
}

printf("Concatenated string: %s", str1);
return 0;
}
