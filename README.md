<div align="center">

# 💊 FarmaU
### Sistema de Gestión de Farmacia

**Universidad de Cuenca · Programación II**

[![Lenguaje](https://img.shields.io/badge/Lenguaje-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Proyecto](https://img.shields.io/badge/Proyecto-Académico-purple.svg)](https://github.com/Bayron-max/farmacia-programacion2)
[![Plataforma](https://img.shields.io/badge/Plataforma-Windows-blue.svg)](https://www.microsoft.com/windows)

Sistema de gestión de farmacia desarrollado en lenguaje C, orientado a la administración de clientes, medicamentos, inventario, ventas, reservas y proveedores mediante estructuras de datos dinámicas y persistencia en archivos de texto.

</div>

---

## 📑 Tabla de Contenidos

- [📌 Descripción del Proyecto](#-descripción-del-proyecto)
- [🎯 Objetivos](#-objetivos)
- [👥 Integrantes](#-integrantes)
- [⚙️ Funcionalidades](#️-funcionalidades)
- [🧠 Estructuras de Datos](#-estructuras-de-datos)
- [🗂️ Organización del Proyecto](#️-organización-del-proyecto)
- [💾 Gestión de Datos](#-gestión-de-datos)
- [📊 Reportes](#-reportes)
- [🚀 Compilación y Ejecución](#-compilación-y-ejecución)
- [🛠️ Tecnologías Utilizadas](#️-tecnologías-utilizadas)
- [📚 Contexto Académico](#-contexto-académico)

---

## 📌 Descripción del Proyecto

**FarmaU** es una aplicación de consola desarrollada en lenguaje C para gestionar las operaciones principales de una farmacia.

El sistema permite administrar clientes y medicamentos, controlar el inventario mediante lotes, registrar ventas, gestionar reservas y mantener información de proveedores.

El proyecto implementa diferentes estructuras de datos dinámicas, permitiendo organizar y manipular la información de forma eficiente. Además, utiliza archivos de texto `.txt` para cargar y almacenar información, así como para generar reportes de las operaciones realizadas.

---

## 🎯 Objetivos

### Objetivo General

Desarrollar un sistema de gestión de farmacia utilizando el lenguaje C y estructuras de datos dinámicas, que permita administrar de manera organizada los procesos relacionados con clientes, medicamentos, inventario, ventas y proveedores.

### Objetivos Específicos

- Implementar árboles binarios de búsqueda para la organización de clientes y medicamentos.
- Gestionar el inventario mediante listas enlazadas de lotes.
- Implementar una cola de atención para administrar el orden de los clientes.
- Registrar y administrar las ventas realizadas.
- Gestionar las reservas de medicamentos.
- Mantener un historial de compras por cliente.
- Utilizar archivos de texto para la persistencia de la información.
- Generar reportes que faciliten el análisis de las operaciones de la farmacia.
- Aplicar técnicas de manejo de memoria dinámica en lenguaje C.

---

## 👥 Integrantes

| Integrante | Rol |
|:---:|:---|
| Bryan Saldaña | Desarrollo del sistema |
| Carolina Sánchez | Desarrollo del sistema |

**Asignatura:** Programación II  
**Institución:** Universidad de Cuenca

---

## ⚙️ Funcionalidades

### 👤 Gestión de Clientes

- Registro de clientes.
- Búsqueda de clientes.
- Organización de clientes mediante un árbol binario de búsqueda.
- Administración del historial de compras.
- Gestión de reservas asociadas a cada cliente.

### 💊 Gestión de Medicamentos

- Registro de medicamentos.
- Búsqueda y administración de medicamentos.
- Organización mediante un árbol binario de búsqueda.
- Control de inventario mediante lotes.
- Gestión de fechas de caducidad.
- Control de disponibilidad de medicamentos.

### 📦 Gestión de Inventario

- Administración de lotes de medicamentos.
- Control de cantidades disponibles.
- Seguimiento de fechas de vencimiento.
- Organización de lotes según su fecha de caducidad.
- Control de stock para las operaciones de venta.

### 🛒 Gestión de Ventas

- Registro de ventas.
- Asociación de ventas con clientes.
- Administración de los detalles de cada venta.
- Actualización del inventario al realizar ventas.
- Registro del historial de compras.

### 📋 Gestión de Reservas

- Registro de reservas de medicamentos.
- Asociación de reservas con clientes.
- Cancelación y administración de reservas.
- Gestión de reservas pendientes.

### 🏭 Gestión de Proveedores

- Registro de proveedores.
- Administración de la información de proveedores.
- Organización mediante listas enlazadas.

### 🧾 Gestión de Atención

- Registro de clientes en la cola de atención.
- Atención de clientes respetando el orden de llegada.
- Administración de la cola mediante una estructura FIFO.

---

## 🧠 Estructuras de Datos

El sistema utiliza diferentes estructuras de datos dinámicas para organizar la información.

| Estructura | Aplicación en FarmaU |
|:---|:---|
| Árbol Binario de Búsqueda (ABB) | Organización de clientes y medicamentos |
| Lista enlazada | Administración de proveedores, ventas y lotes |
| Cola FIFO | Gestión del orden de atención de clientes |
| Pila | Historial de compras de los clientes |
| Listas de detalles | Administración de los medicamentos asociados a ventas y reservas |
| Memoria dinámica | Creación y liberación de nodos durante la ejecución |

Estas estructuras permiten una administración flexible de la información, evitando depender exclusivamente de arreglos estáticos.

---

## 🗂️ Organización del Proyecto

El repositorio está organizado de la siguiente manera:

```text
farmacia-programacion2/
│
├── data/              # Archivos TXT utilizados para almacenar información
│
├── diagrama/          # Diagramas relacionados con el diseño del sistema
│
├── include/           # Archivos de cabecera (.h)
│
├── reportes/          # Reportes generados por el sistema
│
├── src/               # Archivos fuente del programa (.c)
│
└── README.md          # Documentación principal del proyecto
```

---

## 💾 Gestión de Datos

FarmaU utiliza archivos de texto `.txt` para almacenar y recuperar información.

La persistencia de datos permite que el sistema cargue información previamente registrada y la utilice durante la ejecución.

Los archivos de datos se encuentran organizados dentro de la carpeta `data/`.

El sistema utiliza archivos de texto para:

- Cargar información inicial.
- Recuperar registros almacenados.
- Mantener información de las entidades gestionadas.
- Facilitar la persistencia de los datos entre ejecuciones.

---

## 📊 Reportes

El sistema permite generar reportes en formato `.txt`, facilitando la consulta de información relevante para la administración de la farmacia.

Los reportes se almacenan dentro de la carpeta `reportes/`.

Entre los reportes contemplados se encuentran:

- Reporte de medicamentos.
- Reporte de inventario.
- Reporte de ventas.
- Reporte de medicamentos con stock bajo.
- Reporte de medicamentos vencidos o próximos a vencer.
- Reportes relacionados con la actividad de la farmacia.

Los reportes permiten visualizar y analizar la información registrada por el sistema.

---

## 🚀 Compilación y Ejecución

### Requisitos

Para ejecutar el proyecto se requiere:

- Sistema operativo Windows.
- Visual Studio con soporte para lenguaje C.
- Archivos del proyecto FarmaU.

### Pasos para ejecutar

1. Descargar o clonar el repositorio.
2. Abrir el proyecto en Visual Studio.
3. Verificar que los archivos fuente y de cabecera estén incluidos.
4. Compilar el proyecto desde Visual Studio.
5. Ejecutar el programa.
6. Utilizar el menú principal para acceder a las funcionalidades del sistema.

El sistema funciona mediante una interfaz de consola que permite seleccionar las diferentes opciones de gestión.

---

## 🛠️ Tecnologías Utilizadas

| Tecnología | Uso |
|:---|:---|
| Lenguaje C | Desarrollo de la aplicación |
| Visual Studio | Entorno de desarrollo y compilación |
| Git | Control de versiones |
| GitHub | Repositorio del proyecto |
| Archivos TXT | Persistencia de información |
| Estructuras de datos dinámicas | Organización y gestión de los registros |

---

## 📚 Contexto Académico

Este proyecto fue desarrollado como trabajo final de la asignatura **Programación II** de la Universidad de Cuenca.

Su propósito es aplicar los conocimientos adquiridos durante el ciclo académico sobre:

- Programación estructurada.
- Manejo de punteros.
- Memoria dinámica.
- Estructuras de datos.
- Árboles binarios de búsqueda.
- Listas enlazadas.
- Pilas y colas.
- Manejo de archivos.
- Modularización del código.

---

<div align="center">

### 💊 FarmaU
**Sistema de Gestión de Farmacia**

Desarrollado como proyecto académico en la Universidad de Cuenca.

</div>
