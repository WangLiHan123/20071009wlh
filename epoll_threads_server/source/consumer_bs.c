#include<epoll_threads_server.h>

void * consumer_bs(void * arg)
{
	pool_t * pt =NULL;
	pt =(pool_t *)arg;
	task_t tmp;
	printf("Consumer 0x%x ,Ready...\n",(unsigned int)pthread_self());
	while(pt->thread_shutdown){
		pthread_mutex_lock(&pt->lock);
		while(pt->cur==0)
		{
			pthread_cond_wait(&pt->NOT_EMPTY,&pt->lock);
			if(!pt->thread_shutdown){
				pthread_mutex_unlock(&pt->lock);
				printf("consumer 0x%x ,shutdown %d ,thread exit.\n",(unsigned int)pthread_self(),pt->thread_shutdown);
				pthread_exit(NULL);
				}
			if(pt->thread_exitcode>0){
				printf("exitcode %d ,consumer 0x%x pthread_exit.\n",pt->thread_exitcode,(unsigned int)pthread_self());
				--pt->thread_alive;
				--pt->thread_exitcode;
				pthread_mutex_unlock(&pt->lock);
				pthread_exit(NULL);

				}
			}
		tmp=pt->bs_list[pt->reat];
		--(pt->cur);
		pt->reat=(pt->reat+1)%pt->max;
		++(pt->thread_busy);
		pthread_mutex_unlock(&pt->lock);
		pthread_cond_signal(&pt->NOT_FULL);
		tmp.busines(tmp.arg);
		pthread_mutex_lock(&pt->lock);
		--(pt->thread_busy);
		pthread_mutex_unlock(&pt->lock);
		}
	printf("shutdown %d ,consumer thread 0x%x thread_exit.\n",pt->thread_shutdown,(unsigned int)pthread_self());
	pthread_exit(NULL);
	
	
}
