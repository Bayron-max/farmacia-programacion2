#include <stdio.h>

#include "../include/datos.h"
#include "../include/proveedores.h"
#include "../include/medicamentos.h"
#include "../include/lotes.h"
#include "../include/clientes.h"

// Cargar proveedores desde el archivo
Proveedor *cargarProveedores(Proveedor *lista){

    char ruc[14];
    char nombre[100];
    char telefono[11];
    char correo[60];

    //1. Abrir el archivo para leer
    FILE *archivo = fopen("data/proveedores.txt", "r");

    if(archivo == NULL){
        printf("No se pudo abrir proveedores.txt\n");
        return lista;
    }

    // saltar la primera linea porque ahi esta el formato
    fscanf(archivo, "%*[^\n]");

    //2. Leer linea por linea mientras salgan los 4 datos
    // %13[^;] lee hasta 13 letras o hasta encontrar un ;
    while(fscanf(archivo, " %13[^;];%99[^;];%10[^;];%59[^\n]", ruc, nombre, telefono, correo) == 4){

        //3. Si el RUC no esta repetido, se agrega
        if(buscarProveedor(lista, ruc) == NULL){
            Proveedor *nuevo = crearProveedor(ruc, nombre, telefono, correo);

            if(nuevo != NULL){
                lista = insertarProveedor(lista, nuevo);
            }
        }
    }

    //4. Cerrar el archivo
    fclose(archivo);

    return lista;
}

// Cargar medicamentos desde el archivo
Medicamento *cargarMedicamentos(Medicamento *raiz){

    char codigo[10];
    char nombre[100];
    char principio[100];
    char presentacion[50];
    float precio;
    int stockMinimo;

    //1. Abrir el archivo para leer
    FILE *archivo = fopen("data/medicamentos.txt", "r");

    if(archivo == NULL){
        printf("No se pudo abrir medicamentos.txt\n");
        return raiz;
    }

    // saltar la primera linea porque ahi esta el formato
    fscanf(archivo, "%*[^\n]");

    //2. Leer linea por linea mientras salgan los 6 datos
    while(fscanf(archivo, " %9[^;];%99[^;];%99[^;];%49[^;];%f;%d", codigo, nombre, principio, presentacion, &precio, &stockMinimo) == 6){

        //3. Si el codigo no esta repetido, se agrega al ABB
        if(buscarMedicamento(raiz, codigo) == NULL){
            Medicamento *nuevo = crearMedicamento(codigo, nombre, principio, presentacion, precio, stockMinimo);

            if(nuevo != NULL){
                raiz = insertarMedicamento(raiz, nuevo);
            }
        }
    }

    //4. Cerrar el archivo
    fclose(archivo);

    return raiz;
}

// Cargar lotes desde el archivo
void cargarLotes(Medicamento *raiz, Proveedor *listaProveedores){

    char codigoMedicamento[10];
    char codigo[10];
    char caducidad[11];
    int cantidad;
    char ruc[14];

    //1. Abrir el archivo para leer
    FILE *archivo = fopen("data/lotes.txt", "r");

    if(archivo == NULL){
        printf("No se pudo abrir lotes.txt\n");
        return;
    }

    // saltar la primera linea porque ahi esta el formato
    fscanf(archivo, "%*[^\n]");

    //2. Leer linea por linea mientras salgan los 5 datos
    while(fscanf(archivo, " %9[^;];%9[^;];%10[^;];%d;%13s", codigoMedicamento, codigo, caducidad, &cantidad, ruc) == 5){

        //3. Buscar el medicamento y el proveedor del lote
        Medicamento *medicamento = buscarMedicamento(raiz, codigoMedicamento);
        Proveedor *proveedor = buscarProveedor(listaProveedores, ruc);

        //4. Solo se agrega si ambos existen y el lote no esta repetido
        if(medicamento != NULL && proveedor != NULL){

            if(buscarLote(medicamento->lotes, codigo) == NULL){
                Lote *nuevo = crearLote(codigo, caducidad, cantidad, proveedor);

                if(nuevo != NULL){
                    medicamento->lotes = insertarLote(medicamento->lotes, nuevo);
                }
            }
        }
    }

    //5. Cerrar el archivo
    fclose(archivo);
}

// Cargar clientes desde el archivo
Cliente *cargarClientes(Cliente *raiz){

    char cedula[11];
    char nombre[100];
    char direccion[100];
    char telefono[11];
    char correo[60];

    //1. Abrir el archivo para leer
    FILE *archivo = fopen("data/clientes.txt", "r");

    if(archivo == NULL){
        printf("No se pudo abrir clientes.txt\n");
        return raiz;
    }

    // saltar la primera linea porque ahi esta el formato
    fscanf(archivo, "%*[^\n]");

    //2. Leer linea por linea mientras salgan los 5 datos
    while(fscanf(archivo, " %10[^;];%99[^;];%99[^;];%10[^;];%59[^\n]", cedula, nombre, direccion, telefono, correo) == 5){

        //3. Si la cedula no esta repetida, se agrega al ABB
        if(buscarCliente(raiz, cedula) == NULL){
            Cliente *nuevo = crearCliente(cedula, nombre, direccion, telefono, correo);

            if(nuevo != NULL){
                raiz = insertarCliente(raiz, nuevo);
            }
        }
    }

    //4. Cerrar el archivo
    fclose(archivo);

    return raiz;
}



