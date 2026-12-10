#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/types.h>

//$gcc Servidor_Datagrama.c -o Servidor_D
//$./Servidor_D
 
#define PUERTO_SERVIDOR 55555
#define LONGITUD_BUFER 1024
 
int main(int argc, char *argv[])
{
   int fd;
   struct sockaddr_in mi_direccion;
   struct sockaddr_in direccion_cliente;
   int longitud_direccion, n_bytes;
   char bufer[LONGITUD_BUFER];

   if ((fd=socket(AF_INET,SOCK_DGRAM,0))==-1)
   {
      perror("socket");
      exit(1);
   }
 
   mi_direccion.sin_family = AF_INET; 
   mi_direccion.sin_port = htons(PUERTO_SERVIDOR);
   mi_direccion.sin_addr.s_addr = INADDR_ANY;
   bzero(&(mi_direccion.sin_zero), 8);
   printf("Creando socket...\n");
   if(bind(fd,(struct sockaddr *)&mi_direccion,sizeof(struct sockaddr))==-1)
   {
      perror("bind");
      exit(1);
   }
   longitud_direccion=sizeof(struct sockaddr);
   printf("Esperando datos...\n");
   if((n_bytes=recvfrom(fd,bufer,LONGITUD_BUFER,0,(struct sockaddr *)&direccion_cliente,(socklen_t *)&longitud_direccion))==-1)
   {
      perror("recvfrom");
      exit(1);
   }
   printf("Paquete proveniente de: %s\n",inet_ntoa(direccion_cliente.sin_addr));
   printf("Longitud del paquete en bytes: %d\n",n_bytes);
   bufer[n_bytes] = '\0';
   printf("El paquete contiene: %s\n",bufer);
   close(fd);
   return 0;
}