#include<epoll_threads_server.h>

void * accept_busines(void * arg)
{
	int sockfd;
	sockfd=*(int *)arg;
	int csock;
	struct sockaddr_in clientaddr;
	socklen_t addrlen;
	char response[1024];
	char cip[16];
	struct epoll_event node;
	addrlen = sizeof(clientaddr);
	printf("consumer 0x%x,exec accept....\n",(unsigned int)pthread_self());
	if((csock=accept(sockfd,(struct sockaddr*)&clientaddr,&addrlen))==-1){
		perror("consumer call accept failed");
		return NULL;
		}
	
	//set epoll
	node.data.fd=csock;
	node.events=EPOLLIN|EPOLLET;
	if((epoll_ctl(epfd,EPOLL_CTL_ADD,csock,&node))==-1)
	{
		perror("consumer set epoll failed,about csock");
		return NULL;
	}
	//first response
	bzero(response,sizeof(response));
	inet_ntop(AF_INET,&clientaddr.sin_addr.s_addr,cip,16);
	sprintf(response,"hi %s ,connect server successly.\n",cip);
	send(csock,response,strlen(response),MSG_NOSIGNAL);
	return NULL;

	}
