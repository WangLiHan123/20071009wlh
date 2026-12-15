#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<sys/epoll.h>
#include<pthread.h>
#include<string.h>
#include<signal.h>
#include<errno.h>
#define _BUFFER_ 1500
#define _BACKLOG_ 128
#define _EPOLL_SIZE_ 10000
int epfd;//全局树描述符
typedef struct 
{
	void * (*busines)(void *);
	void * arg;
}task_t;

typedef struct
{
	int thread_max;
	int thread_min;
	int thread_alive;
	int thread_busy;
	int thread_shutdown;
	int thread_exitcode;
    //缓存队列
	task_t * bs_list;
	int front;
	int reat;
	int cur;
	int max;
	//线程安全
	pthread_mutex_t lock;
	pthread_cond_t NOT_FULL;
	pthread_cond_t NOT_EMPTY;
	//存储consumer tids
	pthread_t * ctids;
	pthread_t mid;

}pool_t;

int net_initializer(const char*,int);//网络初始化
int epoll_initializer(int);//epoll树创建及设置首个监听
int epoll_listen(int,pool_t *);//epoll循环监听
pool_t * thread_pool_initializer(int,int,int);//线程池创建初始化
int producer_add_task(pool_t *,task_t);//任务添加
void * consumer_bs(void *);//消费者线程函数
void * manager_bs(void *);//管理者线程函数
int if_thread_alive(pthread_t);//使用信号测试线程是否有效（存活）
void * accept_busines(void *);//参数为sock,tco连接任务
void * response_busines(void *);//参数sock,完成数据读写，处理协议
