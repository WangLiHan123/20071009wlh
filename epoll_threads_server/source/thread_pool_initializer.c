#include<epoll_threads_server.h>


pool_t * thread_pool_initializer(int tmax,int tmin, int qmax)
{
	pool_t * pt=NULL;
	if((pt=(pool_t*)malloc(sizeof(pool_t)))==NULL)
	{
		perror("pool_initializer,malloc pool_t failed");
		return NULL;
	}

	pt->thread_max=tmax;
	pt->thread_min=tmin;
	pt->thread_alive=0;
	pt->thread_busy=0;
	pt->thread_shutdown=1;
	pt->thread_exitcode=0;
	if((pt->bs_list=(task_t *)malloc(sizeof(task_t)*qmax))==NULL){
		perror("pool_initializer,malloc bs_list failed");
		return NULL;
	}
	pt->front=0;
	pt->reat=0;
	pt->cur=0;
	pt->max=qmax;
	if(pthread_mutex_init(&pt->lock,NULL)!=0||pthread_cond_init(&pt->NOT_FULL,NULL)!=0||pthread_cond_init(&pt->NOT_EMPTY,NULL)!=0){
		printf("pool_initializer,init lock or cond failed");
		return NULL;
	}
	if((pt->ctids=(pthread_t *)malloc(sizeof(pthread_t)*tmax))==NULL)
	{
		perror("pool_initializer ,malloc ctids failed");
		return NULL;
		}
	bzero(pt->ctids,sizeof(pthread_t)*tmax);
//create consumer
	int err;
	int flag;
	for(flag=0;flag<tmin;flag++){
		if((err=pthread_create(&pt->ctids[flag],NULL,consumer_bs,(void*)pt))>0){
			printf("pool_init,create consumer error:%s\n",strerror(err));
			return NULL;
			
		}
			++(pt->thread_alive);
	}

//create manager
	if((err=pthread_create(&pt->mid,NULL,manager_bs,(void*)pt))>0){
		printf("pool_init create manager error :%s\n",strerror(err));
		return NULL;
		}

	printf("server start ,step [*] ,pool_threads initializer successly pt addr=%p\n",pt);
			return pt;
	}
	

