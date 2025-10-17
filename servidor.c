/***************************************************************************
* Pontificia universidad Javeriana                                         *
* Autor: Jose Cepeda                                                       *
* Materia: Sistemas operativos                                             *
* Tema: Implemnetacion de productor consumidor a partir de pipe named      *
* Descripcion:                                                             *
*          -Archivo:Servidor que permite recibir cadenas, invertirlas y    *
*          reenviarlas al cliente a traves de un FIFO.                     *
***************************************************************************/

/*SERVIDOR*/

#include <stdio.h>/*Permite el uso de funciones estándar de entrada/salida como printf()*/
#include <unistd.h>/*acceso a llamadas al sistema POSIX como read(), write(), close(), sleep()*/
#include <stdlib.h>/*Contiene funciones de gestión de memoria dinámica,control de procesos*/
#include <string.h>/*Permite manipular cadenas de caracteres (strlen, strcpy, strcmp)*/
#include <fcntl.h>
#include <sys/types.h>/*Define tipos de datos usados en llamadas al sistema (pid_t, size_t)*/
#include <sys/stat.h>/*Permite crear archivos FIFOs*/

/*Se define la ruta del archivo FIFO que resolvera como canal de comunicación entre procesos 
* cliente, servidor, el FIFO actua como una cola*/
#define FIFO_FILE "/tmp/fifo_twoway"

/*firma de la funcion reverse_string */
void reverse_string(char *);

/*Funcion principal*/
int main() {
   int fd;/*Descriptor de archivo que representa FIFO*/
   char readbuf[80];/**variable de lectura para almacenar los mensajes recibidos desde cliente*/
   char end[10];/*palabra clave para finalizar la ejecucion del servidor*/
   int to_end;/*variable para comparar si el mensaje recibido es end*/
   int read_bytes;/*numero de bytes leidos del FIFO*/
   
   /* Creación del FIFO, mkfifo() crea un archivo FIFO en el sistema
    * FIFO_FILE: nombre o ruta el archivo
    * S_IFIFO|0640: indica que es un FIFO y asigna permisos de lectura, escritura.
    */
   mkfifo(FIFO_FILE, S_IFIFO|0640);
   /*se define la palabra clave de finalizacion*/
   strcpy(end, "end");
   /*Apertura del FIFO
    *open() abre el archivo FIFO
    * O_RDWR: se abre en modo lectura y escritura
    */
   fd = open(FIFO_FILE, O_RDWR);
   /*Bucle que se ejecuta hasta que reciba la palabra end*/
   while(1) {
      /*Lee el mensaje desde el FIFO
       *read():
       *fd: descripcion del FIFO
       *readbuf: donde se almacena los datos leidos
       *sizeof(readbuf): tamaño maximo a leer
       *la funcion devuelve la cantidad de bytes leidos. 
       */
      read_bytes = read(fd, readbuf, sizeof(readbuf));
      /*se agrega el caracter nulo para marcar el final de la cadena*/
      readbuf[read_bytes] = '\0';
      /*Muesta por consola lo que el servidor recibio y su longitud*/
      printf("FIFOSERVER: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      /*verifica la salida
       *strcmp() compara dos cadenas
       *si son iguales retorna 0, se cierra el FIFO y se termina el programa
       */
      to_end = strcmp(readbuf, end);
      if (to_end == 0) {
         close(fd);/*cierra el FIFO*/
         break;/*Sale del bucle*/
      }
      /*Procesa la cadena recibida
       *reserve_string() invierte el contenido recibido
       */
      reverse_string(readbuf);
      /*Muestra la cadena invertida antes de envirala e vuelta al cliente*/
      printf("FIFOSERVER: Sending Reversed String: \"%s\" and length is %d\n", readbuf, (int) strlen(readbuf));
      /*envia mensaje al cliente
       *write():
       *fd: descriptor del FIFO
       *readbuf: cadena procesada que se va a enviar
       *strlen(readbuf): cantidad de bytes a escribir 
       */
      write(fd, readbuf, strlen(readbuf));
      /*
      *sleep(2): pausa el proceso por 2 segundos
      */
      sleep(2);
      }
   return 0;/*fin del programa principal*/
}

/*esta funcion se encarga de invertir una cadena de carcateres*/
void reverse_string(char *str) {
   int last, limit, first;/*variables para el control de posiciones*/
   char temp; /*variable auxiliar para intercambio*/
   /*strlen(str): devuelve la longitud de la cadena sin contar el carcater nulo*/
   last = strlen(str) - 1;
   /*almacena la mitad de la longitud de la cadena*/
   limit = last/2;
   /*representa el indice del primer caracter*/
   first = 0;
   /*mientras que el indice sea menor que el final, se intercambian los caracteres*/
   while (first < last) {
      /*guarda el caracter inicial en una variable temporal*/
      temp = str[first];
      /*mueve el caracter final a la posicion inicial*/
      str[first] = str[last];
      /*coloca el caracter inicial en la posicion final*/
      str[last] = temp;
      /*Avanza hacia el entro de la cadena*/
      first++;
      /*retrocede desde el final hacia el centro*/
      last--;
   }
   return;
}
