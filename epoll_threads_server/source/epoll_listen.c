#include<epoll_threads_server.h>

int epoll_listen(int sockfd,pool_t * pt)
{
	int readynum;
	struct epoll_event ready_array[_EPOLL_SIZE_];
	int eflag;
	task_t tmp;
	printf("server start,epoll listening...\n");
	while(pt->thread_shutdown){
		if((readynum=epoll_wait(epfd,ready_array,_EPOLL_SIZE_,-1))==-1)
		{
			perror("epoll_listen ,epoll_wait call failed");
			return -1;
		}
		eflag=0;
		while(readynum){
			if(ready_array[eflag].data.fd==sockfd){
				tmp.busines=accept_busines;
				tmp.arg=(void *)&sockfd;
				producer_add_task(pt,tmp);
			}else{
				tmp.busines=response_busines;
				tmp.arg=(void *)&ready_array[eflag].data.fd;
				producer_add_task(pt,tmp);
				}
				--readynum;
				++eflag;
			}
		}
	printf("shutdown close \n");
	return 0;
	}
