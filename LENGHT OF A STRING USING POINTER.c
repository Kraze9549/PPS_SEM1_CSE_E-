#include <stdio.h>
int main()
{
char str[100];
char *pt;
int i = 0;
printf("Enter any string: ");
gets(str);
pt = str;
while (*pt != '\0' && *pt != '\n')
{
i++;
pt++;
}
printf("Length of String = %d", i);
return 0;
}
