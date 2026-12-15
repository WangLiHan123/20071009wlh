#include<epoll_threads_server.h>

int net_initializer(const char *ip,int port)
{
	int sock;
	struct sockaddr_in addr;
	bzero(&addr,sizeof(addr));
	addr.sin_family=AF_INET;
	addr.sin_port = htons(port);
	if(!ip)
		addr.sin_addr.s_addr=INADDR_ANY;
	else
		inet_pton(AF_INET,ip,&addr.sin_addr.s_addr);
	if((sock=socket(AF_INET,SOCK_STREAM,0))==-1){
		perror("net_initializer,sock create failed");
		return -1;
		}
	if((bind(sock,(struct sockaddr *)&addr,sizeof(addr)))==-1){
		
		perror("net_initializer,sock create failed");
		return -1;
		}

		listen(sock,_BACKLOG_);

		printf("server start,step [*] ,net_initializer successly ,sock %d\n",sock);
		return sock;

	
}
