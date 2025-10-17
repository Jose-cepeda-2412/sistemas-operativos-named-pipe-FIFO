/***************************************************************************
* Pontificia universidad Javeriana                                         *
* Autor: Jose Cepeda                                                       *
* Materia: Sistemas operativos                                             *
* Tema: Comunicación entre procesos mediante FIFO(named pipe)              *
* Descripcion:                                                             *
*       -Archivo: implementa el proceso cliente que se comunica            *
*       con el servidor a tarvez de FIFO                                   *
***************************************************************************/


/*CLIENTE*/

/*CLIENTE*/

#include <stdio.h>/*Permite el uso de funciones estándar de entrada/salida como printf()*/
#include <unistd.h>/*acceso a llamadas al sistema POSIX como read(), write(), close(), sleep()*/
#include <stdlib.h>/*Contiene funciones de gestión de memoria dinámica,control de procesos*/
#include <string.h>/*Permite manipular cadenas de caracteres (strlen, strcpy, strcmp)*/
#include <fcntl.h>
#include <sys/types.h>/*Define tipos de datos usados en llamadas al sistema (pid_t, size_t)*/
#include <sys/stat.h>/*Permite crear archivos FIFOs*/

/*definicion de la ruta del FIFO para comunicarse*/
#define FIFO_FILE "/tmp/fifo_twoway"

/*funcion principal*/
int main() {
   int fd;/*Descriptor de archivo que representa FIFO*/
   int end_process;/*indicador de finalizacion*/
   int stringlen;/*Longitud de la cadena ingresada*/
   int read_bytes;/*numero de bytes leidos*/
   char readbuf[80];/*variable de lectura para almacenar los mensajes recibidos desde cliente*/
   char end_str[5];/*Cadena de control para salir del bucle*/
   /*mensaje para el usuario*/
   printf("FIFO_CLIENT: Send messages, infinitely, to end enter \"end\"\n");
   /*apertura o creacion del FIFO
    *open(): - O_CREAT | O_RDWR, crea el archivo FIFO si no existe y se abre en modo lectura, escritura
    */
   fd = open(FIFO_FILE, O_CREAT|O_RDWR);
   /*Inicializa la cadena con end y se usara para comparar con la entrada el ususario*/
   strcpy(end_str, "end");
   /*Bucle que se ejecuta hasta que reciba la palabra end*/
   while (1) {
      /*solicita al usuario un mensaje */
      printf("Enter string: ");
      /*fgets(): lee una linea completa desde stdin, la almacena en readbuf*/
      fgets(readbuf, sizeof(readbuf), stdin);
     /*Calcula la longitud del mensaje*/
      stringlen = strlen(readbuf);
      /*Reemplaza el salto de línea final n por 0*/
      readbuf[stringlen - 1] = '\0';
      /*strcmp():
       *compara la cadena ngresada con end
       */
      end_process = strcmp(readbuf, end_str);
      
      /*si la cadena no es end se envia al servidor*/
        if (end_process != 0) {
        /*write():
         *envia el mensaje a traves del FIFO
         *fd: descriptor del FIFO
         *readbuf: contenido del mensaje
         *strlen(readbuf): tamaño del mensaje
         */
         write(fd, readbuf, strlen(readbuf));
        /*Muestra mensaje confirmando el envio*/
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
        /*read():
         *espera la respuesta del servidor (cadena invertida)
         *readbuf: se utiliza para almacenar la respuesta 
         */
         read_bytes = read(fd, readbuf, sizeof(readbuf));
        /*añade nulo al final de la cadena recibida*/
         readbuf[read_bytes] = '\0';
        /*muestra la cadena invertida*/
         printf("FIFOCLIENT: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
        } else {
        /*si el suario escribe end se envia igualmente al servidor para indicar que debe cerrar*/
         write(fd, readbuf, strlen(readbuf));
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
        /*cierra el FIFO y sale del bucle*/ 
        close(fd);
         break;
        }
    }
        /*fin del programa*/
        return 0;
}
