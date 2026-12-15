#include<epoll_threads_server.h>

void * manager_bs(void * arg){
	
	pool_t * pt=NULL;
	pt=(pool_t *)arg;
	int timeout=1;
	int alive,busy,cur;
	int flag;
	int add;
	int err;
	pthread_detach(pthread_self());
	printf("server step[*] manager 0x%x ready....\n",(unsigned int)pthread_self());
	while(pt->thread_shutdown){
		pthread_mutex_lock(&pt->lock);
		alive=pt->thread_alive;
		busy=pt->thread_busy;
		cur=pt->cur;
		pthread_mutex_unlock(&pt->lock);

		printf("manager 0x%x,alive %d ,busy %d ,idel %d,B/A %.2f%%,A/M %.2f%%\n ",(unsigned int)pthread_self(),alive,busy,alive-busy,(double)busy/alive*100,(double)alive/pt->thread_max*100);

		if((cur>(alive-busy)||(double)busy/alive*100>=70)&&alive+pt->thread_min<=pt->thread_max){
			for(flag=0,add=0;flag<pt->thread_max&&add<pt->thread_min;flag++){
				if(pt->ctids[flag]==0||!if_thread_alive(pt->ctids[flag]))
				{
					if((err=pthread_create(&pt->ctids[flag],NULL,consumer_bs,(void*)pt))>0){
						
						printf("manager bs ,create consumer failed %s\n",strerror(err));
						return NULL;
						}

						pthread_mutex_lock(&pt->lock);
						++(pt->thread_alive);
						pthread_mutex_unlock(&pt->lock);
						add++;
					}
				
				}
			}
			if(busy*2<+(alive-busy)&&alive-pt->thread_min>=pt->thread_min){
				pthread_mutex_lock(&pt->lock);
				pt->thread_exitcode=pt->thread_min;
				pthread_mutex_unlock(&pt->lock);
				for(int i=0;i<pt->thread_min;i++)
					pthread_cond_signal(&pt->NOT_EMPTY);
				}
				sleep(timeout);
		}
		printf("shutdown is %d,managert 0x%x exit.\n",(pt->thread_shutdown),(unsigned int)pthread_self());
		pthread_exit(NULL);
}
