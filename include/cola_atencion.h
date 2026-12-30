#ifndef COLA_ATENCION_H
#define COLA_ATENCION_H

#include "tipos.h"      // para conocer el struct Turno y ColaAtencion

//PROTOTIPOS:

//Encolar
void encolar(ColaAtencion *cola, Cliente *cliente, char fecha[]);

//Mostrar cola
void mostrarCola(ColaAtencion *cola);

//Ver Siguiente
void verSiguiente(ColaAtencion *cola);

//Atender (descolar)
void atender(ColaAtencion *cola);

// Liberar toda la cola
void liberarCola(ColaAtencion *cola);

// Comprobacion extra para 5.Eliminar
int estaEnCola(ColaAtencion *cola, Cliente *cliente);


#endif