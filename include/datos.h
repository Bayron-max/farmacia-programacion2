#ifndef DATOS_H
#define DATOS_H

#include "tipos.h"

//PROTOTIPOS:

Proveedor *cargarProveedores(Proveedor *lista);

Medicamento *cargarMedicamentos(Medicamento *raiz);

void cargarLotes(Medicamento *raiz, Proveedor *listaProveedores);

Cliente *cargarClientes(Cliente *raiz);

#endif