#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // 1. 参数校验
  if (argc < 2) {
    fprintf(2, "usage: xargs command...\n");
    exit(1);
  }

  char *xargv[MAXARG];
  int xargc = 0;

  // 2. 拷贝初始的基础参数 
  // 例如输入 "xargs echo line"，xargv 里会先装入 "echo" 和 "line"
  for (int i = 1; i < argc; i++) {
    xargv[xargc++] = argv[i];
  }

  char buf[512];
  int buf_pos = 0;
  char c;

  // 3. 状态机：逐字符读取标准输入到buf (文件描述符 0)
  while (read(0, &c, 1) == 1) {
    if (c == '\n') {
      // 遇到换行符，说明成功截获了管道传来的一行数据
      buf[buf_pos] = '\0'; // 将缓冲区的字符数组变成合法的 C 字符串
      
      xargv[xargc] = buf;  // 把新读到的字符串拼接到参数列表最后
      xargv[xargc + 1] = 0; // 【关键】exec 需要以 null (0) 结尾的指针数组

      // 4. 发射！(fork + exec)
      if (fork() == 0) {
        // 子进程执行命令
        exec(xargv[0], xargv);
        // 如果 exec 成功，子进程的代码会被新程序覆盖，下面的 printf 不会执行
        fprintf(2, "xargs: exec failed\n");
        exit(1);
      } else {
        // 父进程负责给子进程“收尸”，防止产生僵尸进程
        wait(0); 
      }
      
      // 5. 状态重置，清空偏移量，准备读取下一行
      buf_pos = 0;
    } else {
      // 正常字符，存入缓冲区
      buf[buf_pos++] = c;
    }
  }

  // 6. 完美收尾：处理最后一行没有 '\n' 结尾的极端边界情况
  if (buf_pos > 0) {
    buf[buf_pos] = '\0';
    xargv[xargc] = buf;
    xargv[xargc + 1] = 0;
    if (fork() == 0) {
      exec(xargv[0], xargv);
      fprintf(2, "xargs: exec failed\n");
      exit(1);
    } else {
      wait(0);
    }
  }

  exit(0);
}