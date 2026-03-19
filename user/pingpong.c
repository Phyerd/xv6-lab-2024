#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc,char *argv[])
{
    int pid;
    int pipe0[2],pipe1[2];
    char buf[] = {'a'};
    pipe(pipe0);
    pipe(pipe1);
    int ret = fork();

    if(ret == 0)//说明是子进程内容
    {
        pid = getpid();
        close(pipe0[0]);
        close(pipe1[1]);
        read(pipe1[0],buf,1);
        printf("%d: received ping\n",pid);
        write(pipe0[1],buf,1);
        exit(0);
    }else//说明是父进程内容
    {
        pid = getpid();
        close(pipe0[1]);
        close(pipe1[0]);
        write(pipe1[1],buf,1);
        read(pipe0[0],buf,1);
        printf("%d: received pong\n",pid);
        exit(0);
    }
}
