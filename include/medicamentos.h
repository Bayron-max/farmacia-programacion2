#ifndef MEDICAMENTOS_H
#define MEDICAMENTOS_H

#include "tipos.h"

//PROTOTIPOS:

Medicamento *crearMedicamento(char codigo[], char nombre[], char principio[], char presentacion[], float precio, int stockMinimo);

Medicamento *insertarMedicamento(Medicamento *raiz, Medicamento *nuevo);

void mostrarMedicamentos(Medicamento *raiz);

Medicamento *registrarMedicamento(Medicamento *raiz);

Medicamento *buscarMedicamento(Medicamento *raiz, char codigo[]);

void modificarMedicamento(Medicamento *raiz, char codigo[]);

Medicamento *eliminarMedicamento(Medicamento *raiz, char codigo[]);


// Mostrar los datos de UN SOLO medicamento (se usa al buscar)
void mostrarDatosMedicamento(Medicamento *medicamento);

// LIBERAR MEMORIA
void liberarArbolMedicamentos(Medicamento *raiz);

#endif