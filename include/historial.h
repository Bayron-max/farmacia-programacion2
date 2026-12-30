#ifndef HISTORIAL_H
#define HISTORIAL_H

#include "tipos.h"

//PROTOTIPOS:

void apilarHistorial(Cliente *cliente, Venta *venta);

void mostrarHistorial(Cliente *cliente);

// LIBERAR MEMORIA
void liberarHistorial(Cliente *cliente);

#endif