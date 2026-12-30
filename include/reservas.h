#ifndef RESERVAS_H
#define RESERVAS_H

#include "tipos.h"

//PROTOTIPOS:

Reserva *crearReserva(int codigo, char fecha[]);

void agregarReserva(Cliente *cliente, Reserva *nueva);

DetalleReserva *buscarDetalleReserva(Reserva *reserva, Medicamento *medicamento);

void agregarDetalleReserva(Reserva *reserva, Medicamento *medicamento, int cantidad);

int stockVigente(Lote *lista, char fecha[]);

int registrarReserva(Cliente *cliente, Medicamento *raiz, int codigo);

//MOSTRAR Y CANCELAR

void mostrarReservas(Cliente *cliente);

void liberarReserva(Reserva *reserva);

// LIBERAR MEMORIA
void liberarReservasCliente(Cliente *cliente);

int cancelarReserva(Cliente *cliente, int codigo);

Reserva *buscarReserva(Cliente *cliente, int codigo);

void concretarReserva(ListaVentas *ventas, Cliente *cliente, int codigo);

int medicamentoEnReservas(Cliente *raiz, Medicamento *medicamento);

#endif