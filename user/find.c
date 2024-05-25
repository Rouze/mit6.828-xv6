#include"kernel/types.h"
#include"kernel/stat.h"
#include"user/user.h"
#include"kernel/fs.h"
#include"kernel/fcntl.h"

char *
fmtname(char *path)
{
	char *p;
	//找到最后一个'/'后面的第一个字母
	for(p=path+strlen(path);p>=path && *p != '/';p--);
	p++;
	return p;
}

void 
find(char *path,const char *name)
{
	char buf[512],*p;
	int fd;
	struct dirent de;
	struct stat st;
	if((fd=open(path,O_RDONLY))<0){
		printf("find: cannot open %s\n",path);
		return;
	}
	if(strlen(path)+1+DIRSIZ+1>sizeof buf){
		printf("find: path too long\n");
		return;
	}
	strcpy(buf,path);
	p = buf+strlen(buf);
	*p++ = '/';
	while(read(fd,&de,sizeof(de))==sizeof(de)){
		if(strcmp(de.name,"")==0||strcmp(de.name,".")==0||strcmp(de.name,"..")==0)
			continue;
		memmove(p,de.name,DIRSIZ);
		p[DIRSIZ] = 0;
		if(strcmp(de.name,name)==0){
			printf("%s\n",buf);
		}
		if(stat(buf,&st)<0){
			printf("find: cannot stat %s\n",buf);
			continue;
		}
		if(st.type == T_DIR){
			find(buf,name);
		}
	}
	close(fd);
}

int
main(int argc,char *argv[])
{
	int i;
	if(argc < 3){
		printf("find usage: find dir file\n");
		exit(-1);
	}else{
		for(i=2;i<argc;i++)
			find(argv[1],argv[i]);
		exit(0);
	}
}
