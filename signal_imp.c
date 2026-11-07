#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
#include<unistd.h>
#include<sys/types.h>
void sig_parent(int n,siginfo_t *info,void *arg)
{
	//打印
	printf("parent pid %d,code [%d]\n",getpid(),info->si_int);
	union sigval val;
	val.sival_int = ++(info->si_int);
	//回传
	sigqueue(getpid()+1,SIGUSR1,val);
	usleep(300000);
}

void sig_child(int n,siginfo_t *info,void *arg)
{
	//打印
	printf("child pid %d,code [%d]\n",getpid(),info->si_int);
	union sigval val;
	val.sival_int = ++(info->si_int);
	//回传
	sigqueue(getppid(),SIGUSR2,val);
	usleep(300000);
}

int main(void)
{

	//父进程对SIGUSER2进行捕捉设定
	struct sigaction act,oact;
	act.sa_sigaction=sig_parent;
	act.sa_flags=SA_SIGINFO;
	sigemptyset(&act.sa_mask);
	sigaction(SIGUSR2,&act,&oact);

	//创建子进程
	pid_t pid;
	pid = fork();
	if(pid>0){
		sleep(0);
		//first send
		union sigval val;
		val.sival_int = 1;
		sigqueue(getpid()+1,SIGUSR1,val);
		while(1)
			sleep(1);
	}else if(pid == 0){
		//以下5行代码未执行完毕，父进程SIGUSR1信号抵达，子进程被杀死
		//子进程继承父进程屏蔽字，而后子进程完成捕捉
		sigset_t block_mask;
		sigemptyset(&block_mask);
		sigaddset(&block_mask,SIGUSR1);
		sigprocmask(SIG_BLOCK,&block_mask,NULL);

    struct sigaction act,oact;
	act.sa_sigaction=sig_child;
	act.sa_flags=SA_SIGINFO;
	sigemptyset(&act.sa_mask);
	sigaction(SIGUSR1,&act,&oact);
	//子进程解除屏蔽
	sigemptyset(&block_mask);
	sigprocmask(SIG_SETMASK,&act.sa_mask,NULL);
	while(1)
		sleep(1);

	}else{
		//error

	}

	return 0;

}
