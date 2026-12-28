#include <stdio.h>

#include "../include/clientes.h"
#include "../include/utils.h"
#include "../include/cola_atencion.h"

int main(){

    Cliente *raiz = NULL;
    int opcion;

    //case: 3
    char cedula[11];
    Cliente *encontrado;

    //case: 6
    ColaAtencion cola = {0, NULL, NULL};
    char fecha[11];

    //case: 8
    int respuesta;

    do{
        //printf(".\n");
        printf("FarmaU\n");
        printf("1. Registrar\n");
        printf("2. Mostrar\n");
        printf("3. Buscar\n");
        printf("4. Modificar\n");
        printf("5. Eliminar\n");
        printf("6. Encolar\n");
        printf("7. Mostrar cola\n");
        printf("8. Ver siguiente y Atender\n");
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
            
            // Modificar clientes
            case 4:
                printf("Modificar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);
                modificarCliente(raiz, cedula);
                clean();
            break;

            // Eliminar clientes y Comprueba si el cliente esta en espera 
            case 5:

                printf("Eliminar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                //1. Busca al cliente
                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("Cliente no encontrado\n");
                    pausa();
                    clean();
                }
                //2. No se elimina si esta esperando en la cola
                else if(estaEnCola(&cola, encontrado) == 1){
                    printf("No se puede eliminar, esta en la cola de atencion\n");
                    pausa();
                    clean(); 
                }
                //3. Si fue encontrado y ya NO esta en la cola se puede eliminar del ABB
                else{
                    raiz = eliminarCliente(raiz, cedula);
                    clean();
                    printf("Eliminado correctamente.\n\n");
                }
            break;

            // Encolar
            case 6:
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);
                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("Cliente no encontrado\n");
                    pausa();
                    clean();
                }else{
                    printf("Ingrese la fecha (dd/mm/aaaa): ");
                    scanf(" %10s", fecha);
                    encolar(&cola, encontrado, fecha);
                    clean();
                    printf("Agregado correctamente.\n\n");
                }
            break;

            // Mostrar cola
            case 7:
                mostrarCola(&cola);
                pausa();
                clean();
            break;

            // Ver siguiente y atender (descolar)
            case 8:
                verSiguiente(&cola);

                if(cola.inicio != NULL){

                    // repite hasta que ingrese 1 o 0
                    do{
                        printf("Desea atenderlo? 1.Si | 0.No: ");
                        if(scanf(" %d", &respuesta) != 1){
                            scanf("%*[^\n]");   // bota las letras
                            respuesta = -1;
                        }

                        if(respuesta != 0 && respuesta != 1){
                            printf("Opcion no valida.\n");
                        }
                    }while(respuesta != 0 && respuesta != 1);

                    if(respuesta == 1){
                        printf("Cliente con turno %d fue atendido correctamente.\n\n", cola.inicio->num);
                        atender(&cola);
                    }else{
                        printf("Regresando al menu...\n\n");
                    }
                }

                pausa();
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