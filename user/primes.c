#include"kernel/types.h"
#include"user/user.h"

void worker(int rfd,int wfd)
{
        int prime;
        int n;
        close(wfd);
        if(read(rfd,&prime,sizeof(prime))==0){
                close(rfd);
                close(wfd);
                exit(0);
        }
        printf("prime %d\n",prime);
        int p[2];
        pipe(p);
        if(fork()==0){
                worker(p[0],p[1]);
                exit(0);
        }else{
                close(p[0]);
                while(read(rfd,&n,sizeof(n))){
                        if(n%prime!=0){
                                write(p[1],&n,sizeof(n));
                        }
                }
                close(rfd);
                close(p[1]);
                wait(0);
        }
}

int main(int argc,char *argv[])
{
        int p[2];
        pipe(p);
        if(fork()==0){
                worker(p[0],p[1]);
                exit(0);
        }else{
                close(p[0]);
                for(int i=2;i<=35;i++){
                        write(p[1],&i,sizeof(i));
                }
                close(p[1]);
                wait(0);
        }
	return 0;
}
