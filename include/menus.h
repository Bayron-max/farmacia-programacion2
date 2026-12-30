#ifndef MENUS_H
#define MENUS_H

#include "tipos.h"

//PROTOTIPOS:

Cliente *menuClientes(Cliente *raiz, ColaAtencion *cola);

Medicamento *menuMedicamentos(Medicamento *raiz, Proveedor *listaProveedores);

void menuAtencion(ColaAtencion *cola, Cliente *raiz);

Proveedor *menuProveedores(Proveedor *lista);


#endif