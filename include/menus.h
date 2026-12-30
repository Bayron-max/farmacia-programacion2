#ifndef MENUS_H
#define MENUS_H

#include "tipos.h"

//PROTOTIPOS:

/*ANTES: Cliente *menuClientes(Cliente *raiz, ColaAtencion *cola);*/
Cliente *menuClientes(Cliente *raiz, ColaAtencion *cola, ListaVentas *ventas);

Medicamento *menuMedicamentos(Medicamento *raiz, Proveedor *listaProveedores);

/*Antes: void menuAtencion(ColaAtencion *cola, Cliente *raiz);*/
void menuAtencion(ColaAtencion *cola, Cliente *raiz, ListaVentas *ventas, Medicamento *raizMedicamento);

Proveedor *menuProveedores(Proveedor *lista);

int menuVentas(Cliente *raiz, Medicamento *raizMedicamento, ListaVentas *ventas, int numReserva);





#endif