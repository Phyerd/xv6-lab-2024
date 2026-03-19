#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc,char *argv[])
{
    if(argc!=2){
        fprintf(2, "usage: sleep tickets error!\n");
        exit(1);
    }
    //atoi->将字符串转换成整型数据
    int ticks = atoi(argv[1]);
    int ret   = sleep(ticks);
    exit(ret);
}