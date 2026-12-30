#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/medicamentos.h"
#include "../include/utils.h"
#include "../include/lotes.h"

Medicamento *crearMedicamento(char codigo[], char nombre[], char principio[], char presentacion[], float precio, int stockMinimo){

    Medicamento *nuevo = malloc(sizeof(Medicamento));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    strcpy(nuevo->codigo, codigo);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->principio, principio);
    strcpy(nuevo->presentacion, presentacion);
    nuevo->precio = precio;
    nuevo->stockMinimo = stockMinimo;

    nuevo->estado = 1;      // 1:activo | 0:inactivo
    nuevo->lotes = NULL;    // los lotes se agregan despues

    nuevo->izq = NULL;
    nuevo->der = NULL;

    return nuevo;
}

// raiz es el primer medicamento que se inserta en el arbol
Medicamento *insertarMedicamento(Medicamento *raiz, Medicamento *nuevo){

    // 1. Si el arbol esta vacio, nuevo pasa a ser la raiz
    if(raiz == NULL){
        return nuevo;
    }

    //2. Si codigo es menor, va a la izq
    if(strcmp(nuevo->codigo, raiz->codigo) < 0){
        raiz->izq = insertarMedicamento(raiz->izq, nuevo);
    }
    //3. Si codigo es mayor, va a la der
    else if(strcmp(nuevo->codigo, raiz->codigo) > 0){
        raiz->der = insertarMedicamento(raiz->der, nuevo);
    }

    //4. Si son iguales, liberar nuevo con free
    else{
        printf("El medicamento ya existe\n");
        free(nuevo);
        pausa();
    }

    return raiz;
}

// Inorden: salen ordenados por codigo
void mostrarMedicamentos(Medicamento *raiz){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        return;
    }

    //2. Llamar con el hijo izq
    mostrarMedicamentos(raiz->izq);

    // Imprimir
    printf("%-8s %-25.25s %-8.2f %-7d ", raiz->codigo, raiz->nombre, raiz->precio, calcularStock(raiz->lotes));

    if(raiz->estado == 1){
        printf("Activo\n");
    }else{
        printf("Inactivo\n");
    }

    //4. Llamar con el hijo der
    mostrarMedicamentos(raiz->der);
}

// Registrar medicamento
Medicamento *registrarMedicamento(Medicamento *raiz){

    char codigo[10];
    char nombre[100];
    char principio[100];
    char presentacion[50];
    float precio = 0;       // empiezan en 0 por si se ingresa mal
    int stockMinimo = 0;

    //1. Pedir primero el codigo
    printf("Codigo: ");
    scanf(" %9s", codigo);

    //2. Si ya existe, avisar y salir sin pedir lo demas
    if(buscarMedicamento(raiz, codigo) != NULL){
        printf("El medicamento ya existe\n");
        pausa();
        clean();
        return raiz;
    }

    //3. Pedir los demas datos
    printf("Nombre comercial: ");
    scanf(" %99[^\n]", nombre);

    printf("Principio activo: ");
    scanf(" %99[^\n]", principio);

    printf("Presentacion: ");
    scanf(" %49[^\n]", presentacion);

    printf("Precio unitario: ");
    precio = leerPrecio();

    printf("Stock minimo: ");
    stockMinimo = leerEntero(0);

    //4. Crear el nodo
    Medicamento *nuevo = crearMedicamento(codigo, nombre, principio, presentacion, precio, stockMinimo);

    //5. Insertar el nodo
    if(nuevo == NULL){
        printf("No se pudo insertar\n");
        pausa();
        clean();
        return raiz;
    }else{
        raiz = insertarMedicamento(raiz, nuevo);
        clean();
        printf("Se registro correctamente.\n\n");
    }

    return raiz;
}

// Buscar medicamento
Medicamento *buscarMedicamento(Medicamento *raiz, char codigo[]){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        return NULL;
    }

    //2. Si el codigo es igual, devolver raiz
    if(strcmp(codigo, raiz->codigo) == 0){
        return raiz;
    }
    //3. Si es menor, busca a la izq
    else if(strcmp(codigo, raiz->codigo) < 0){
        return buscarMedicamento(raiz->izq, codigo);
    }
    //4. Si es mayor, busca a la der
    else{
        return buscarMedicamento(raiz->der, codigo);
    }
}

// Modificar medicamento
void modificarMedicamento(Medicamento *raiz, char codigo[]){

    int opcion;

    //1. Buscar el medicamento y guardarlo
    Medicamento *encontrado = buscarMedicamento(raiz, codigo);

    if(encontrado == NULL){
        printf("Medicamento no encontrado\n");
        pausa();
        return;
    }

    //2. Mini menu para elegir el dato
    do{
        printf("\nModificar datos de: %s\n", encontrado->nombre);
        printf("1. Nombre\n");
        printf("2. Principio activo\n");
        printf("3. Presentacion\n");
        printf("4. Precio\n");
        printf("5. Stock minimo\n");
        printf("6. Estado\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        switch(opcion){
            case 1:
                printf("Nuevo nombre: ");
                scanf(" %99[^\n]", encontrado->nombre);
                clean();
                printf("Nombre actualizado\n");
            break;

            case 2:
                printf("Nuevo principio activo: ");
                scanf(" %99[^\n]", encontrado->principio);
                clean();
                printf("Principio activo actualizado\n");
            break;

            case 3:
                printf("Nueva presentacion: ");
                scanf(" %49[^\n]", encontrado->presentacion);
                clean();
                printf("Presentacion actualizada\n");
            break;

            case 4:
                printf("Nuevo precio: ");
                encontrado->precio = leerPrecio();
                clean();
                printf("Precio actualizado\n");
            break;

            case 5:
                printf("Nuevo stock minimo: ");
                encontrado->stockMinimo = leerEntero(0);
                clean();
                printf("Stock minimo actualizado\n");
            break;

            case 6:
                if(encontrado->estado == 1){
                    encontrado->estado = 0;
                    clean();
                    printf("Ahora esta Inactivo\n");
                }else{
                    encontrado->estado = 1;
                    clean();
                    printf("Ahora esta Activo\n");
                }
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida\n");
            break;
        }
    }while(opcion != 0);
}

// Eliminar medicamento
Medicamento *eliminarMedicamento(Medicamento *raiz, char codigo[]){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        printf("Medicamento no encontrado\n");
        pausa();
        return NULL;
    }

    //2. Si el codigo es menor, izq
    if(strcmp(codigo, raiz->codigo) < 0){
        raiz->izq = eliminarMedicamento(raiz->izq, codigo);
    }
    //3. Si es mayor, der
    else if(strcmp(codigo, raiz->codigo) > 0){
        raiz->der = eliminarMedicamento(raiz->der, codigo);
    }
    //4. Nodo encontrado, se elimina
    else{

        Medicamento *hijo = NULL;

        // 4a. si no tiene hijo izquierdo, sube el derecho
        if(raiz->izq == NULL){
            hijo = raiz->der;
            free(raiz);
            return hijo;
        }
        // 4b. si no tiene hijo derecho, sube el izquierdo
        else if(raiz->der == NULL){
            hijo = raiz->izq;
            free(raiz);
            return hijo;
        }
        // 4c. dos hijos, sube el sucesor
        else{
            //aux
            Medicamento *padre = raiz;
            Medicamento *sucesor = raiz->der;

            // buscar el menor del lado derecho
            while(sucesor->izq != NULL){
                padre = sucesor;
                sucesor = sucesor->izq;
            }

            // si no es hijo directo, sacarlo de su lugar
            if(padre != raiz){
                padre->izq = sucesor->der;
                sucesor->der = raiz->der;
            }

            sucesor->izq = raiz->izq;
            free(raiz);
            return sucesor;
        }
    }

    return raiz;
}



// Mostrar los datos de UN SOLO medicamento (se usa al buscar)
void mostrarDatosMedicamento(Medicamento *medicamento){

    //1. Imprimir los datos
    printf("\nDatos\n");
    printf("Codigo: %s\n", medicamento->codigo);
    printf("Nombre: %s\n", medicamento->nombre);
    printf("Principio activo: %s\n", medicamento->principio);
    printf("Presentacion: %s\n", medicamento->presentacion);
    printf("Precio: %.2f\n", medicamento->precio);
    printf("Stock minimo: %d\n", medicamento->stockMinimo);

    //2. estado guarda 1 o 0, aqui se muestra como texto
    if(medicamento->estado == 1){
        printf("Estado: Activo\n");
    }else{
        printf("Estado: Inactivo\n");
    }
}

// libera todo el arbol de medicamentos
void liberarArbolMedicamentos(Medicamento *raiz){
    if(raiz == NULL){
        return;
    }

    liberarArbolMedicamentos(raiz->izq);
    liberarArbolMedicamentos(raiz->der);

    liberarLotes(raiz->lotes);

    free(raiz);
}

