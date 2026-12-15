#include<epoll_threads_server.h>

int producer_add_task(pool_t* pt,task_t ts)
{
	pthread_mutex_lock(&pt->lock);
	if(pt->thread_shutdown){
		while(pt->cur==pt->max){
			pthread_cond_wait(&pt->NOT_FULL,&pt->lock);
			if(!pt->thread_shutdown){
				pthread_mutex_unlock(&pt->lock);
				printf("producer_add_task failed\n");
				return -1;
				
				}
			}
			pt->bs_list[pt->front]=ts;
			++pt->cur;
			pt->front=(pt->front+1)%pt->max;
			pthread_cond_signal(&pt->NOT_EMPTY);
			printf("producer add task addr%p\n",&ts);
		
		}else{
			
			printf("shutdown is %d ,return -1\n",pt->thread_shutdown);
			pthread_mutex_unlock(&pt->lock);
			return -1;
			}
			pthread_mutex_unlock(&pt->lock);
			return 0;
}
