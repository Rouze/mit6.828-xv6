#include"kernel/types.h"
#include"user/user.h"
#include"kernel/param.h"
int
main(int argc,char *argv[])
{
	int i,j;
	char c;
	static char *ag[MAXARG];
	if(argc > MAXARG -2){
		printf("Exceed MAXARG:%d\n",MAXARG);
		exit(-1);
	}

	for(i=1;i<argc;i++){
		ag[i-1]=argv[i];
	}
	j=0;
	i--;
	ag[i]=malloc(sizeof(char)*16);
	while(read(0,&c,sizeof(c))){
		if(c!='\n'){
			ag[i][j++]=c;
		}else{
			ag[i][j]=0;
			i++;
			j=0;
			ag[i]=malloc(sizeof(char)*16);
		}
	}
	ag[i] = 0;
	if(fork()==0){
		exec(ag[0],ag);
	}else{
		wait(0);
	}
	exit(0);
}
