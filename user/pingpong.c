#include"kernel/types.h"
#include"user/user.h"

int
main(int argc,char *argv[])
{
	int p[2];
	pipe(p);
	char sig;
	if(fork()==0){
		read(p[0],&sig,1);
		printf("%d: received ping\n",getpid());
		write(p[1],&sig,1);

	}else{
		write(p[1],&sig,1);
		read(p[0],&sig,1);
		printf("%d: received pong\n",getpid());

	}
	return 0;
	
}

