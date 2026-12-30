#include <stdio.h>

#include "../include/reportes.h"
#include "../include/utils.h"
#include "../include/reservas.h"    // stockVigente

// recorre el arbol, escribe los de stock bajo y devuelve cuantos son
int recorrerStockBajo(FILE *salida, Medicamento *raiz, char hoy[]){

    if(raiz == NULL){
        return 0;
    }

    int total = recorrerStockBajo(salida, raiz->izq, hoy);

    int stock = stockVigente(raiz->lotes, hoy);

    if(raiz->estado == 1 && stock < raiz->stockMinimo){
        fprintf(salida, "%-8s %-25.25s %-8d %d\n", raiz->codigo, raiz->nombre, stock, raiz->stockMinimo);
        total = total + 1;
    }

    return total + recorrerStockBajo(salida, raiz->der, hoy);
}

// titulo de la tabla y llamada al recorrido
void mostrarStockBajo(FILE *salida, Medicamento *raiz, char hoy[]){

    fprintf(salida, "\nMedicamentos con stock bajo al %s\n\n", hoy);
    fprintf(salida, "%-8s %-25s %-8s %s\n", "Codigo", "Nombre", "Stock", "Minimo");
    fprintf(salida, "--------------------------------------------------\n");

    if(recorrerStockBajo(salida, raiz, hoy) == 0){
        fprintf(salida, "No hay medicamentos con stock bajo\n");
    }
}

// recorre el arbol y revisa los lotes de cada medicamento
int recorrerCaducidad(FILE *salida, Medicamento *raiz, char hoy[]){

    if(raiz == NULL){
        return 0;
    }

    int total = recorrerCaducidad(salida, raiz->izq, hoy);

    Lote *lote = raiz->lotes;

    while(lote != NULL){
        int dias = fechaADias(lote->caducidad) - fechaADias(hoy);

        // solo lotes con unidades
        if(lote->cantidad > 0 && dias <= 30){
            fprintf(salida, "%-25.25s %-8s %-12s %-8d ", raiz->nombre, lote->codigo, lote->caducidad, lote->cantidad);

            if(dias < 0){
                fprintf(salida, "Caducado\n");
            }else{
                fprintf(salida, "Faltan %d dias\n", dias);
            }
            total = total + 1;
        }
        lote = lote->sig;
    }

    return total + recorrerCaducidad(salida, raiz->der, hoy);
}

// titulo de la tabla y llamada al recorrido
void mostrarCaducidad(FILE *salida, Medicamento *raiz, char hoy[]){

    fprintf(salida, "\nLotes caducados y por caducar al %s\n\n", hoy);
    fprintf(salida, "%-25s %-8s %-12s %-8s %s\n", "Medicamento", "Lote", "Caduca", "Cant.", "Estado");
    fprintf(salida, "------------------------------------------------------------------------\n");

    if(recorrerCaducidad(salida, raiz, hoy) == 0){
        fprintf(salida, "No hay lotes caducados ni por caducar\n");
    }
}