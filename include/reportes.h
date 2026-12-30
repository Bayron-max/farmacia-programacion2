#ifndef REPORTES_H
#define REPORTES_H

#include <stdio.h>      // FILE
#include "tipos.h"

//PROTOTIPOS:

void mostrarStockBajo(FILE *salida, Medicamento *raiz, char hoy[]);

void mostrarCaducidad(FILE *salida, Medicamento *raiz, char hoy[]);

void mostrarTop5(FILE *salida, Medicamento *raiz, ListaVentas *ventas);

void mostrarIngresos(FILE *salida, ListaVentas *ventas, char desde[], char hasta[]);

void generarReportes(Medicamento *raiz, ListaVentas *ventas, char hoy[], char desde[], char hasta[]);

#endif