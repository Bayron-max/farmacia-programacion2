#ifndef LOTES_H
#define LOTES_H

#include "tipos.h"

//PROTOTIPOS:

Lote *crearLote(char codigo[], char caducidad[], int cantidad, Proveedor *proveedor);

Lote *insertarLote(Lote *lista, Lote *nuevo);

Lote *buscarLote(Lote *lista, char codigo[]);

void registrarLote(Medicamento *raiz, char codigoMedicamento[], Proveedor *listaProveedores);

void mostrarLotes(Lote *lista);

int calcularStock(Lote *lista);

void liberarLotes(Lote *lista);

#endif