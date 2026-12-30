#ifndef REPORTES_H
#define REPORTES_H

#include <stdio.h>      // FILE
#include "tipos.h"

//PROTOTIPOS:

void mostrarStockBajo(FILE *salida, Medicamento *raiz, char hoy[]);

void mostrarCaducidad(FILE *salida, Medicamento *raiz, char hoy[]);

#endif