#include <stdio.h>     
#include <stdlib.h>     
#include <string.h>     // strcpy(,) | strcmp(a, b): da negativo si a es menor, positivo si es mayor y 0 si son iguales.

#include "../include/clientes.h"
#include "../include/utils.h"    //clean, pausa
#include "../include/historial.h"
#include "../include/reservas.h"

Cliente *crearCliente(char cedula[], char nombre[], char direccion[], char telefono[], char correo[]){

    //1. Pedir memoria con malloc
    Cliente *nuevo = malloc(sizeof(Cliente));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    //2. Usamos strcpy para copiar cada dato
    strcpy(nuevo->cedula, cedula);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->direccion, direccion);
    strcpy(nuevo->telefono, telefono);
    strcpy(nuevo->correo, correo);

    //3. Estado (Por defecto sera 1 = activo)
    nuevo->estado = 1;

    //HISTORIAL
    nuevo->historial = NULL;    // la pila empieza vacia
    //RESERVA
    nuevo->reservas = NULL;     // empieza sin reservas

    //4.Nodos  
    nuevo->izq = NULL;
    nuevo->der = NULL;

    return nuevo;
}

// raiz es el primer cliente que se inserta en el arbol
Cliente *insertarCliente(Cliente *raiz, Cliente *nuevo){

    // 1. Si el arbol esta vacio, nuevo pasa a ser la raiz
    if(raiz == NULL){
        return nuevo; 
    }

    //2. Si cedula es menor, va a la izq
    if(strcmp(nuevo->cedula, raiz->cedula) < 0){
        raiz->izq = insertarCliente(raiz->izq, nuevo);
    }
    //3. Si cedula es mayor, va a la der
    else if(strcmp(nuevo->cedula, raiz->cedula) > 0){
        raiz->der = insertarCliente(raiz->der, nuevo);
    }

    //4. Si son iguales, liberar nuevo con free
    else{
        printf("\nEl usuario ya existe\n");
        free(nuevo);
        pausa();
    }

    return raiz;
}

// Mostar con In-Orden
void mostrarClientes(Cliente *raiz){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        return;
    }

    //2. Llamar con el hijo izq
    mostrarClientes(raiz->izq);

    //3. Imprimir la fila
    printf("%-12s %-30.30s %-12s ", raiz->cedula, raiz->nombre, raiz->telefono);

    if(raiz->estado == 1){
        printf("Activo\n");
    }else{
        printf("Inactivo\n");
    }

    //4. Llamar con el hijo der
    mostrarClientes(raiz->der);
}

// Registrar cliente
Cliente *registrarCliente(Cliente *raiz){

    char cedula[11];       
    char nombre[100];      
    char direccion[100];
    char telefono[11];    
    char correo[60];
    
    //1. Pedir primero la cedula
    printf("Cedula: ");
    leerCedula(cedula);

    //2. Si ya existe, avisar y salir sin pedir lo demas
    if(buscarCliente(raiz, cedula) != NULL){
        printf("El cliente ya existe\n");
        pausa();
        clean();
        return raiz;
    }

    //3. Pedir los demas datos
    printf("Nombre: ");
    scanf(" %99[^\n]", nombre);

    printf("Direccion: ");
    scanf(" %99[^\n]", direccion);

    printf("Telefono: ");
    leerTelefono(telefono);
    
    printf("Correo: ");
    leerCorreo(correo);

    //4. Crear el nodo
    Cliente *nuevo = crearCliente(cedula, nombre, direccion, telefono, correo);

    //5. Insertar el nodo
    if(nuevo == NULL){
        printf("No se pudo insertar\n");
        pausa();
        clean();
        return raiz;
    }else{
        raiz = insertarCliente(raiz, nuevo);
        clean();
        printf("Se registro correctamente.\n\n");
    }
    
    return raiz;
}

// Buscar cliente
Cliente *buscarCliente(Cliente *raiz, char cedula[]){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        return NULL;
    }

    //2. Si la cedula es igual, devolver raiz
    if(strcmp(cedula, raiz->cedula) == 0){
        return raiz;
    }
    //3. Si es menor, busca a la izq
    else if(strcmp(cedula, raiz->cedula) < 0){
        return buscarCliente(raiz->izq, cedula);
    }
    //4. Si es mayor, busca a la der
    else{
        return buscarCliente(raiz->der, cedula);
    }
}

// Modificar Cliente
void modificarCliente(Cliente *raiz, char cedula[]){
    
    int opcion;

    //1. Buscar al cliente y guardarlo
    Cliente *encontrado = buscarCliente(raiz, cedula);

    if(encontrado == NULL){
        printf("Cliente no encontrado\n");
        pausa();
        return;
    }

    //2. Mini menu para elegir el dato
    do{
        printf("\nModificar datos de: %s\n", encontrado->nombre);
        printf("1. Nombre\n");
        printf("2. Direccion\n");
        printf("3. Telefono\n");
        printf("4. Correo\n");
        printf("5. Estado\n");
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
                printf("Nueva direccion: ");
                scanf(" %99[^\n]", encontrado->direccion);
                clean();
                printf("Direccion actualizada\n");
            break;

            case 3:
                printf("Nuevo telefono: ");
                leerTelefono(encontrado->telefono);
                clean();
                printf("Telefono actualizado\n");
            break;

            case 4:
                printf("Nuevo correo: ");
                leerCorreo(encontrado->correo);
                clean();
                printf("Correo actualizado\n");
            break;

            case 5:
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

// Eliminar Cliente
Cliente *eliminarCliente(Cliente *raiz, char cedula[]){

    //1. Si no hay nodo, regresa
    if(raiz == NULL){
        printf("Cliente no encontrado\n");
        pausa();
        return NULL;
    }

    // 2. si la cedula es menor, izq
    if(strcmp(cedula, raiz->cedula) < 0){
        raiz->izq = eliminarCliente(raiz->izq, cedula);
    }
    // 3. si es mayor, der
    else if(strcmp(cedula, raiz->cedula) > 0){
        raiz->der = eliminarCliente(raiz->der, cedula);
    }
    // 4. Nodo encontrado, se elimina
    else{

        //aux
        Cliente *hijo = NULL;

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
            Cliente *padre = raiz;
            Cliente *sucesor = raiz->der;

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

// libera todo el arbol de clientes
void liberarArbolClientes(Cliente *raiz){
    if(raiz == NULL){
        return;
    }

    liberarArbolClientes(raiz->izq);
    liberarArbolClientes(raiz->der);

    liberarHistorial(raiz);
    liberarReservasCliente(raiz);

    free(raiz);
}














