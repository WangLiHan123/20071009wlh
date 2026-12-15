#include<epoll_threads_server.h>

int main(void)
{
	int server_sock;
	pool_t *pt =NULL;
	server_sock = net_initializer(NULL,8080);
	epoll_initializer(server_sock);
	pt=thread_pool_initializer(100,10,1000);
	epoll_listen(server_sock,pt);
	return 0;
}
