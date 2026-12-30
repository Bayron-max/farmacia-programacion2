#ifndef CLIENTES_H
#define CLIENTES_H

#include "tipos.h"      // para conocer el struct Cliente

//PROTOTIPOS:

// crea un cliente en memoria y devuelve su direccion
Cliente *crearCliente(char cedula[], char nombre[], char direccion[], char telefono[], char correo[]);

// coloca el cliente en el ABB segun la cedula y devuelve la raiz
Cliente *insertarCliente(Cliente *raiz, Cliente *nuevo);

//Mostrar
void mostrarClientes(Cliente *raiz);

// Registrar cliente
Cliente *registrarCliente(Cliente *raiz);

// Buscar cliente
Cliente *buscarCliente(Cliente *raiz, char cedula[]);

// Modificar Cliente
void modificarCliente(Cliente *raiz, char cedula[]);

// Eliminar Cliente
Cliente *eliminarCliente(Cliente *raiz, char cedula[]);

// LIBERAR MEMORIA
void liberarArbolClientes(Cliente *raiz);

#endif