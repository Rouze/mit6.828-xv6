#include"kernel/types.h"
int
f(int a,int b,int c,int d,int e,int f,int g,int h,int i,int j)
{
	int x=10;
	for(x=0;x<1024;x++){
		if(x%2==0)
			a+=b;
	}
	return a+b+c+d+e+f+g+h-i+j;
	
}
struct node{
	int x;
	int y;
	uint64 z;
};
int
g(struct node a)
{
	for(int i=0;i<1024;i++){
		if(i%2==0)
			a.x+=a.y;
		else
			a.z+=2;
	}
	return a.x+a.z+f(1,2,3,4,5,6,7,8,9,10);
}

int
main(int argc,char **argv)
{
	struct node a;
	a.x = 2;
	a.y = 1;
	a.z = 3;
	return g(a)+f(1,2,3,4,5,6,7,8,9,10);
}
