#include<sys/mman.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<regex.h>

int main()
{
	int fd;
	fd=open("url.html",O_RDWR);
	int fsize=lseek(fd,0,SEEK_END);
	char* mmap_ptr=NULL;
	char* copy_ptr=NULL;
	mmap_ptr=mmap(NULL,fsize,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
	close(fd);
	copy_ptr=mmap_ptr;

	char* regstr="<a[ \\t]*[^>]*href=\"\\([^\"]*\\)\">\\([^<]*\\)</a>";
	off_t regnum=3;
	regmatch_t match[regnum];
	regex_t reg;

	regcomp(&reg,regstr,0);

	char href[512];
	char title[512];

	while((regexec(&reg,mmap_ptr,regnum,match,0))==0)
	{
		bzero(href,sizeof(href));
		bzero(title,sizeof(title));

		snprintf(href,match[1].rm_eo-match[1].rm_so+1,"%s",mmap_ptr+match[1].rm_so);
		snprintf(title,match[2].rm_eo-match[2].rm_so+1,"%s",mmap_ptr+match[2].rm_so);
		printf("%s\t%s\n",href,title);

		mmap_ptr+=match[0].rm_eo;
	}

	regfree(&reg);
	munmap(copy_ptr,fsize);
	printf("done\n");
	
	return 0;
}
