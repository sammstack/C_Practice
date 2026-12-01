#include <stdio.h>

void add_one(int arr[],int len)
{
  for (i=0;i<len;i++)
    arr[i]=arr[i]+1;
}

int main(void)
{
  int num[3]={10,20,30};
  add_one(num,3);
  printf("%d %d %d\n", nums[0], nums[1], nums[2]);
  return 0;
}


//It prints 11 21 31.

/*
while loop but its a thumb rule to use i for countdown,as using len may lose  its original value.
Ofcourse len can be copied as its an int.
And if you wanna use copy of an array you can go with the below:
for (int i = 0; i < len; ++i)
    copy[i] = original[i];

void add_one(int arr[], int len)
{
    while (len > 0)
    {
        --len;                     len is now the last unprocessed index 
        arr[len] = arr[len] + 1;
    }
} 
*/



