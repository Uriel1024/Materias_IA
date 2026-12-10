#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<string.h>

//$gcc Servidor_Stream.c -o Servidor_S
//$./Servidor_S [Puerto]
 
int main(int argc, char **argv)
{
   if(argc <= 1)
   {
      perror("\nNo se ingreso puerto en los parametros\n");
      exit(-1);
   }
   int fd,fd2,longitud_cliente,puerto;
   puerto=atoi(argv[1]);
   struct sockaddr_in servidor;
   struct sockaddr_in cliente;
   servidor.sin_family= AF_INET;
   servidor.sin_port = htons(puerto);
   servidor.sin_addr.s_addr = INADDR_ANY;
   bzero(&(servidor.sin_zero),8);
   if (( fd=socket(AF_INET,SOCK_STREAM,0) )<0)
   {
      perror("Error de apertura de socket");
      exit(-1);
   }
   if(bind(fd,(struct sockaddr*)&servidor, sizeof(struct sockaddr))==-1)
   {
      printf("error en bind() \n");
      exit(-1);
   }
   if(listen(fd,5) == -1)
   {
      printf("error en listen()\n");
      exit(-1);
   }
   while(1) 
   {
      longitud_cliente= sizeof(struct sockaddr_in);
      if ((fd2 = accept(fd,(struct sockaddr *)&cliente,&longitud_cliente))==-1)
      {
         printf("error en accept()\n");
	 exit(-1);
      }
      send(fd2,"Bienvenido a mi servidor.\n",26,0);
      close(fd2);
   }
   close(fd);
   return 0;
}