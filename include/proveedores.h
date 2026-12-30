#ifndef PROVEEDORES_H
#define PROVEEDORES_H

#include "tipos.h"

//PROTOTIPOS:

Proveedor *crearProveedor(char ruc[], char nombre[], char telefono[], char correo[]);

Proveedor *insertarProveedor(Proveedor *lista, Proveedor *nuevo);

Proveedor *buscarProveedor(Proveedor *lista, char ruc[]);

Proveedor *registrarProveedor(Proveedor *lista);

void mostrarProveedores(Proveedor *lista);

// LIBERAR MEMORIA
void liberarProveedores(Proveedor *lista);

#endif