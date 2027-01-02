#include <stdio.h>

int main()
{
  int epr; //Expect a warning here while building; Unused var.
  
  int a = 10;
  int b = 20;

  printf("Hello world\n");
  printf("Sum of a and b = %d", a + b);
  return 0;
}
