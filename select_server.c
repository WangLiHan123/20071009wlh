#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/select.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#define PORT 8080
#define BACKLOG 16

int main(void)
{
	int server_sock;
	struct sockaddr_in server_addr;
	int client_io_array[1024];
	int i,maxfd;
	fd_set allset;
	fd_set rset;
	int ready_num;
	char buf[1024];

	server_sock = socket(AF_INET,SOCK_STREAM,0);

	if(server_sock==-1)
	{
		perror("socket");
		exit(1);
		}
	int opt=1;
	setsockopt(server_sock,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

	memset(&server_addr,0,sizeof(server_addr));
	server_addr.sin_family=AF_INET;
	server_addr.sin_addr.s_addr=htonl(INADDR_ANY);
	server_addr.sin_port=htons(PORT);

	if(bind(server_sock,(struct sockaddr *)&server_addr,sizeof(server_addr))==-1){
		perror("bind");
		exit(1);
		}
	if(listen(server_sock,BACKLOG)==-1)
	{
		perror("listen");
		exit(1);
		}


	for(i=0;i<1024;i++)
	{
		client_io_array[i]=-1;

		}

FD_ZERO(&allset);
FD_SET(server_sock,&allset);
maxfd=server_sock;

printf("select server listening on port %d...\n",PORT);


while(1){
	rset=allset;
	ready_num=select(maxfd+1,&rset,NULL,NULL,NULL);
	if(ready_num==-1){
		perror("select");
		break;

		}


	if(FD_ISSET(server_sock,&rset)){
		struct sockaddr_in client_addr;
		socklen_t addr_len=sizeof(client_addr);
		int client_sock=accept(server_sock,(struct sockaddr*)&client_addr,&addr_len);
		if(client_sock==-1)
		{
			perror("accept");
			continue;
			}
		for(i=0;i<1024;i++)
		{
			if(client_io_array[i]==-1){
				client_io_array[i]=client_sock;
				break;
				}
	
	}

	if(i==1024){
		close(client_sock);
		continue;
		}
	FD_SET(client_sock,&allset);
	if(client_sock>maxfd){
		maxfd=client_sock;
		ready_num--;
		if(ready_num==0)continue;
		}
	}

for(i=0;i<1024;i++)
{
	int cur=client_io_array[i];
	if(cur==-1||!FD_ISSET(cur,&rset))continue;
	int n=recv(cur,buf,1024-1,0);
	if(n<=0){
		FD_CLR(cur,&allset);
		close(cur);
		client_io_array[i]=-1;
		printf("client fd=%d disconnected\n",cur);
		}else{
			buf[n]='\0';
			printf("fd=%d recv:%s",cur,buf);
			send(cur,buf,n,0);
			}
	}

maxfd=server_sock;
for(i=0;i<1024;i++){
	if(client_io_array[i]>maxfd)
	{
		maxfd=client_io_array[i];
		}
		}
	}
	close(server_sock);
	return 0;
	}
