#include"kernel/types.h"
#include"user/user.h"
#include"kernel/sysinfo.h"

int main(int argc,char *argv[])
{
	struct sysinfo sinfo;
	if(sysinfo(&sinfo)<0){
		fprintf(3,"sysinfo failed");
		return -1;
	}
	printf("%d %d\n",sinfo.nproc,sinfo.freemem);

	return 0;
}
