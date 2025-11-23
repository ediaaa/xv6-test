#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void run(char* program,char** args)
{
    if(fork()==0)
    {
        exec(program,args);
        exit(0);
    }
    return;
}

int main(int argc,char *argv[])
{
    char buf[2048];  //字符缓冲
    char* p = buf,* last_p = buf;
    char* argsbuf[128]; //参数缓冲
    char** args = argsbuf;

    for(int i = 1;i < argc;i++)
    {
        *args = argv[i];
        args++;
    }

    char** pa = args;//原参数之后
    while(read(0,p,1)!=0)//标准输入进入字符缓冲
    {
        if(*p == ' '|| *p =='\n')
        {
            *p = '\0';
            *(pa++) = last_p; //找到一整个参数就加入参数缓冲
            last_p = p+1;//更新加入位置（下一个参数的开头）


            if(*p == '\n')//遇到换行就执行
            {
                *pa = 0;
                run(argv[1],argsbuf);
                pa = args;
            }
        }
        p++;
    
    }
    if(pa!= args)
    {
        *p='\0';
        *(pa++)=last_p;
        *pa = 0;
        run(argv[1],argsbuf);
    }
    while (wait(0)!=-1)
    {
        /* code */
    }
    exit(0);
    
}