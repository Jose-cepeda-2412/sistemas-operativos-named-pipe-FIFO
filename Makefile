##############################################
#                                            #
#       Pontificia Universidad Javeriana     #
#       Autor: José Cepeda                   #
#       Materia: Sistemas Operativos          #
#       Makefile                              #
#       Script para automatizar la            #
#       compilación y limpieza de los         #
#       programas cliente y servidor          #
##############################################

# Compilador a usar
GCC = gcc

FLAGS =

MODULO =

# Lista de programas a compilar
PROGRAMAS = cliente servidor

cliente:
	$(GCC) $(FLAGS) $@.c -o $@

servidor:
	$(GCC) $(FLAGS) $@.c -o $@

clean:
	$(RM) $(PROGRAMAS)
