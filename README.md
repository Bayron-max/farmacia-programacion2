# FarmaU
## Sistema de Gestión de Farmacia

Universidad de Cuenca  
Asignatura: Programación II

FarmaU es un sistema de consola desarrollado en lenguaje C para apoyar la gestión de una farmacia. Permite administrar clientes, medicamentos, inventario, ventas, reservas y proveedores mediante estructuras de datos dinámicas.

## Tabla de contenidos

- [Descripción del proyecto](#descripción-del-proyecto)
- [Objetivos](#objetivos)
- [Integrantes](#integrantes)
- [Funcionalidades](#funcionalidades)
- [Estructuras de datos](#estructuras-de-datos)
- [Organización del proyecto](#organización-del-proyecto)
- [Gestión de datos](#gestión-de-datos)
- [Reportes](#reportes)
- [Compilación y ejecución](#compilación-y-ejecución)
- [Tecnologías utilizadas](#tecnologías-utilizadas)
- [Contexto académico](#contexto-académico)

---

## Descripción del proyecto

FarmaU es una aplicación de consola que permite administrar las operaciones principales de una farmacia. El programa organiza la información de clientes, medicamentos, lotes, proveedores, ventas y reservas.

El proyecto utiliza estructuras de datos dinámicas y archivos de texto para cargar información y generar reportes.

## Objetivos

### Objetivo general

Desarrollar un sistema de gestión de farmacia en lenguaje C que permita administrar de forma organizada la información y las operaciones principales del establecimiento.

### Objetivos específicos

- Organizar clientes y medicamentos mediante árboles binarios de búsqueda.
- Administrar el inventario por medio de lotes.
- Gestionar la atención de clientes mediante una cola.
- Registrar ventas y mantener el historial de compras.
- Administrar las reservas de medicamentos.
- Cargar información desde archivos de texto.
- Generar reportes sobre las operaciones de la farmacia.
- Aplicar el uso de memoria dinámica y la liberación de memoria.

## Integrantes

- Bryan Saldaña
- Carolina Sánchez

## Funcionalidades

### Clientes

- Registrar y buscar clientes.
- Administrar la información de los clientes.
- Consultar el historial de compras.
- Gestionar las reservas asociadas a cada cliente.

### Medicamentos e inventario

- Registrar y buscar medicamentos.
- Administrar los lotes de cada medicamento.
- Controlar las cantidades disponibles.
- Organizar los lotes según su fecha de caducidad.
- Consultar la disponibilidad de medicamentos.

### Ventas

- Registrar ventas asociadas a clientes.
- Incluir el detalle de los medicamentos vendidos.
- Actualizar las cantidades del inventario.
- Registrar las compras en el historial del cliente.

### Reservas

- Registrar reservas de medicamentos.
- Consultar y cancelar reservas.
- Gestionar las reservas pendientes.

### Proveedores

- Registrar y administrar proveedores.
- Asociar proveedores con los lotes correspondientes.

### Atención

- Registrar clientes en la cola de atención.
- Atenderlos respetando el orden de llegada.

## Estructuras de datos

Para organizar la información, el sistema utiliza las siguientes estructuras:

| Estructura | Uso |
|:---|:---|
| Árbol binario de búsqueda | Organización de clientes y medicamentos |
| Listas enlazadas | Administración de proveedores, lotes, ventas y reservas |
| Cola FIFO | Organización del orden de atención |
| Pila | Historial de compras de cada cliente |
| Listas de detalles | Información de los medicamentos incluidos en ventas y reservas |

También se utiliza memoria dinámica para crear y liberar los nodos durante la ejecución del programa.

## Organización del proyecto

La carpeta del proyecto está organizada de la siguiente manera:

```text
farmacia-programacion2/
|
|-- data/        Archivos TXT utilizados para cargar información
|-- diagrama/    Diagramas del diseño del sistema
|-- include/     Archivos de cabecera (.h)
|-- reportes/    Reportes generados por el programa
|-- src/         Archivos fuente (.c)
|-- README.md    Documentación del proyecto
```

## Gestión de datos

El programa utiliza archivos de texto `.txt` ubicados en la carpeta `data/` para cargar información inicial de clientes, medicamentos, lotes y proveedores.

Estos archivos sirven como datos de entrada para el funcionamiento del sistema.

## Reportes

FarmaU genera reportes en formato `.txt`, que se guardan en la carpeta `reportes/`.

Los reportes disponibles son:

- `top5.txt`: muestra el reporte Top 5 de medicamentos.
- `stock_minimo.txt`: presenta los medicamentos que requieren revisar su nivel de existencias.
- `ingresos.txt`: muestra los ingresos de ventas para un intervalo seleccionado.
- `caducidad.txt`: presenta información de medicamentos vencidos o próximos a vencer.

## Compilación y ejecución

El proyecto está desarrollado en lenguaje C y sus archivos fuente se encuentran en la carpeta `src/`, mientras que los archivos de cabecera están en `include/`.

Para ejecutar el programa:

1. Abrir el proyecto en el entorno de desarrollo utilizado.
2. Verificar que los archivos fuente y de cabecera estén incluidos.
3. Compilar el programa.
4. Ejecutar la aplicación desde el entorno de desarrollo.

Se debe mantener disponibles las carpetas `data/` y `reportes/` para que el programa pueda acceder a los archivos de entrada y generar los reportes.

## Tecnologías utilizadas

- Lenguaje C
- Visual Studio
- Archivos de texto (`.txt`)
- Git y GitHub

## Contexto académico

FarmaU fue desarrollado como trabajo final de la asignatura Programación II de la Universidad de Cuenca.

El proyecto permite aplicar temas estudiados durante el ciclo, como programación modular, punteros, memoria dinámica, árboles binarios de búsqueda, listas enlazadas, pilas, colas y manejo de archivos.
