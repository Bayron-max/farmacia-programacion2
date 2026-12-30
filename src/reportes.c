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

// suma las unidades vendidas de un medicamento en todas las ventas
int cantidadVendida(ListaVentas *ventas, Medicamento *medicamento){

    int total = 0;
    Venta *venta = ventas->inicio;

    while(venta != NULL){
        DetalleVenta *detalle = venta->detalles;

        while(detalle != NULL){
            if(detalle->medicamento == medicamento){
                total = total + detalle->cantidad;
            }
            detalle = detalle->sig;
        }
        venta = venta->sig;
    }

    return total;
}

// recorre el arbol y guarda los 5 mas vendidos, de mayor a menor
void recorrerTop5(Medicamento *raiz, ListaVentas *ventas, Medicamento *top[], int cantidades[]){

    if(raiz == NULL){
        return;
    }

    recorrerTop5(raiz->izq, ventas, top, cantidades);

    int total = cantidadVendida(ventas, raiz);

    // buscar en que puesto entra
    for(int i = 0; i < 5; i++){
        if(total > cantidades[i]){

            // los de abajo bajan un puesto, el quinto sale
            for(int j = 4; j > i; j--){
                top[j] = top[j - 1];
                cantidades[j] = cantidades[j - 1];
            }

            top[i] = raiz;
            cantidades[i] = total;
            break;
        }
    }

    recorrerTop5(raiz->der, ventas, top, cantidades);
}

// Top 5 medicamentos mas vendidos por cantidad
void mostrarTop5(FILE *salida, Medicamento *raiz, ListaVentas *ventas){

    Medicamento *top[5] = {NULL, NULL, NULL, NULL, NULL};
    int cantidades[5] = {0, 0, 0, 0, 0};

    recorrerTop5(raiz, ventas, top, cantidades);

    fprintf(salida, "\nTop 5 medicamentos mas vendidos\n\n");
    fprintf(salida, "%-7s %-8s %-25s %s\n", "Puesto", "Codigo", "Nombre", "Vendidos");
    fprintf(salida, "--------------------------------------------------\n");

    if(top[0] == NULL){
        fprintf(salida, "No hay ventas registradas\n");
    }

    for(int i = 0; i < 5 && top[i] != NULL; i++){
        fprintf(salida, "%-7d %-8s %-25.25s %d\n", i + 1, top[i]->codigo, top[i]->nombre, cantidades[i]);
    }
}

// ingresos de las ventas entre dos fechas, incluidas las dos
void mostrarIngresos(FILE *salida, ListaVentas *ventas, char desde[], char hasta[]){

    float suma = 0;
    Venta *actual = ventas->inicio;

    fprintf(salida, "\nIngresos del %s al %s\n\n", desde, hasta);
    fprintf(salida, "%-7s %-12s %-30s %s\n", "Venta", "Fecha", "Cliente", "Total");
    fprintf(salida, "------------------------------------------------------------\n");

    while(actual != NULL){
        int fecha = fechaANumero(actual->fecha);

        if(fecha >= fechaANumero(desde) && fecha <= fechaANumero(hasta)){
            fprintf(salida, "%-7d %-12s %-30.30s %.2f\n", actual->num, actual->fecha, actual->cliente->nombre, actual->total);
            suma = suma + actual->total;
        }
        actual = actual->sig;
    }

    fprintf(salida, "------------------------------------------------------------\n");
    fprintf(salida, "%-51s %.2f\n", "TOTAL DE INGRESOS", suma);
}

// GENERAR REPORTES

// crea los 4 archivos en la carpeta reportes
void generarReportes(Medicamento *raiz, ListaVentas *ventas, char hoy[], char desde[], char hasta[]){

    FILE *archivo;

    //1. Top 5
    archivo = fopen("reportes/top5.txt", "w");     // "w" crea el archivo para escribir

    if(archivo == NULL){
        printf("No se pudo crear, revise la carpeta reportes\n");
        return;
    }
    mostrarTop5(archivo, raiz, ventas);
    fclose(archivo);

    //2. Stock minimo
    archivo = fopen("reportes/stock_minimo.txt", "w");

    if(archivo == NULL){
        printf("No se pudo crear stock_minimo.txt\n");
        return;
    }
    mostrarStockBajo(archivo, raiz, hoy);
    fclose(archivo);

    //3. Ingresos
    archivo = fopen("reportes/ingresos.txt", "w");

    if(archivo == NULL){
        printf("No se pudo crear ingresos.txt\n");
        return;
    }
    mostrarIngresos(archivo, ventas, desde, hasta);
    fclose(archivo);

    //4. Caducidad
    archivo = fopen("reportes/caducidad.txt", "w");

    if(archivo == NULL){
        printf("No se pudo crear caducidad.txt\n");
        return;
    }
    mostrarCaducidad(archivo, raiz, hoy);
    fclose(archivo);

    printf("\nReportes creados en la carpeta reportes\n");
}

