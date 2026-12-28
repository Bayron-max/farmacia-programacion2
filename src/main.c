#include <stdio.h>

#include "../include/clientes.h"
#include "../include/utils.h"

int main(){

    Cliente *raiz = NULL;
    int opcion;

    //case: 3
    char cedula[11];
    Cliente *encontrado;

    do{
        //printf(".\n");
        printf("FarmaU\n");
        printf("1. Registrar\n");
        printf("2. Mostrar\n");
        printf("3. Buscar\n");
        printf("4. Modificar\n");
        printf("0. Salir\n");

        printf("Ingrese la opcion: \n");
        //exito = 1 | fallo = 0
        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");   // descarta lo que quedo en la linea
            opcion = -1;        // cae en default
        }

        clean();

        switch(opcion){

            // Registrar cliente
            case 1:
                printf("Registrar\n");
                //Funcion que pide los datos, crea nodo e inserta
                raiz = registrarCliente(raiz);
                clean();
                printf("Se registro correctamente.\n\n");
                //poner un pausa() en medio???? para q se vea antes de limpiar
            break;

            // Mostrar clientes
            case 2:
                if(raiz == NULL){
                    printf("No hay clientes\n");
                }else{
                    mostrarClientes(raiz);
                }
                pausa();
                clean();
            break;

            // Buscar clientes
            case 3:
                printf("Buscar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                //Busca y guarda si lo encontro
                encontrado = buscarCliente(raiz, cedula);
                
                //Verificar
                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else{

                    printf("\nDatos\n");
                    printf("Cedula: %s\n", encontrado->cedula);
                    printf("Nombre: %s\n", encontrado->nombre);
                    printf("Direccion: %s\n", encontrado->direccion);
                    printf("Telefono: %s\n", encontrado->telefono);
                    printf("Correo: %s\n", encontrado->correo);

                    if(encontrado->estado == 1){
                        printf("Estado: Activo\n");
                    }else{
                        printf("Estado: Inactivo\n");
                    }
                }

                pausa();
                clean();
            break;

            case 4:
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);
                modificarCliente(raiz, cedula);
                clean();
            break;

            case 0:
                clean();
                printf("Gracias por preferirnos.\n");
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }

    }while(opcion != 0);

    return 0;
}