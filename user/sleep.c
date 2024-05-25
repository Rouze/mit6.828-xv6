#include"kernel/types.h"
#include"user/user.h"

int
main(int argc,char *argv[])
{
	if(argc==1){
		printf("time argument is needed\n");
		return -1;
	}
	sleep(atoi(argv[1]));
	exit(0);
}
