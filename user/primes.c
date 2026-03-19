#include "kernel/types.h"
#include "user/user.h"

/*
 * Run as a prime-number processor
 * the listenfd is from your left neighbor
 */
void process(int) __attribute__((noreturn));

void process(int listenfd) {
  int my_num = 0;
  int forked = 0;
  int passed_num = 0;
  int pipes[2];
  while (1) {
    int read_bytes = read(listenfd, &passed_num, 4);

    //确认当前级数据已经全部筛选完毕
    if (read_bytes == 0) {
      close(listenfd);
      if (forked) {
        //当前级数据已经筛选完毕，不用再向子进程写入数据
        close(pipes[1]);
        //等待子进程
        int child_pid;
        wait(&child_pid);
      }
      exit(0);
    }

    //通过passed_num获取当前级最左边的数（最小质数）
    if (my_num == 0) {
      my_num = passed_num;
      printf("prime %d\n", my_num);
    }

    // not my prime multiple, pass along
    if (passed_num % my_num != 0) {
        //该部分创建子进程
        if (!forked) {
        pipe(pipes);
        forked = 1;
        int ret = fork();
        if (ret == 0) {
          // i am the child
          close(pipes[1]);
          close(listenfd);
          process(pipes[0]);
        } else {
          // i am the parent
          close(pipes[0]);
        }
      }

      // pass the number to right neighbor
      write(pipes[1], &passed_num, 4);
    }
  }
}

int main(int argc, char *argv[]) {
  int pipes[2];
  pipe(pipes);

  int ret = fork();
  if (ret == 0) {
    // ---- 子进程：作为流水线的第一级 ----
    close(pipes[1]); // 读端不需要写数据
    process(pipes[0]); // 开始消费数据
    exit(0);
  } else {
    // ---- 父进程：负责源源不断地生成数字 ----
    close(pipes[0]); // 写端不需要读数据
    for (int i = 2; i <= 280; i++) {
      write(pipes[1], &i, 4);
    }
    close(pipes[1]); // 写完所有数字后，关闭写端，发送 EOF
    
    int status;
    wait(&status);   // 等待整条流水线上的所有子进程执行完毕
    exit(0);
  }
}