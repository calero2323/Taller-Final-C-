/*
====================================================================
IMPLEMENTACION: Deportivo.cpp
PROPOSITO: Implementacion de metodos especializados para Deportivo
FORMULA PRECIO: Deportivo agrega +12% en compra, +30% en venta (mayor margen)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Deportivo.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa aceleracion y cambios a 0
Deportivo::Deportivo()
{
    aceleracion = cambios = 0;
}

// Destructor
Deportivo::~Deportivo()
{
    // No requiere limpieza especial
}

// Metodo: setAceleracion()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide tiempo de aceleracion 0-100 km/h en segundos
// SALIDA: Asigna aceleracion
void Deportivo::setAceleracion(){
    cout<<"ingrese cuanto tarda en segundos su vehiculo de 0-100km: ";
    cin>>aceleracion;
}

// Metodo: setCambios()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide numero de cambios (velocidades de transmision)
// SALIDA: Asigna cambios
void Deportivo::setCambios(){
    cout<<"ingrese cuantos cambios posee el deportivo: ";
    cin>>cambios;
}

// Metodo: setPrecioCompra() - Especializado para Deportivo
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioCompra)
// PROCESO: Llama al metodo base, luego agrega 12% (preciocompra * 1.12)
// SALIDA: Modifica preciocompra con incremento de 12%
void Deportivo::setPrecioCompra(){
    Vehiculo::setPrecioCompra();
    preciocompra = preciocompra + (preciocompra * 0.12);
}

// Metodo: setPrecioVenta() - Especializado para Deportivo
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioVenta)
// PROCESO: Llama al metodo base, luego agrega 30% de ganancia (mayor margen)
// SALIDA: Modifica precioventa con incremento de 30%
void Deportivo::setPrecioVenta(){
    Vehiculo::setPrecioVenta();
    precioventa = precioventa + (precioventa * 0.3);
}

// Metodo: setGanancias()
// ENTRADA: compra (precio de compra), venta (precio de venta)
// PROCESO: Calcula ganancias = venta - compra
// SALIDA: Asigna ganancias
void Deportivo::setGanancias(long long compra, long long venta){
    ganancias = venta - compra;
}

// Metodo: getAceleracion()
// ENTRADA: Ninguna
// SALIDA: Retorna tiempo de aceleracion 0-100 en segundos
int Deportivo::getAceleracion(){ return aceleracion; }

// Metodo: getCambios()
// ENTRADA: Ninguna
// SALIDA: Retorna numero de cambios del deportivo
int Deportivo::getCambios(){ return cambios; }

// Metodo: getInfo()
// ENTRADA: Ninguna
// PROCESO: Concatena info del vehiculo base + datos deportivos
// SALIDA: String con informacion completa del vehiculo deportivo
string Deportivo::getInfo(){
    return Vehiculo::getInfo() + "\nAceleracion en segundos(0-100km): " + to_string(aceleracion) + "\nCambios: " + to_string(cambios);
}
