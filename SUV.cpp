/*
====================================================================
IMPLEMENTACION: SUV.cpp
PROPOSITO: Implementacion de metodos especializados para SUV
FORMULA PRECIO: SUV agrega +7% en compra, +20% en venta
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "SUV.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa capacidad de carga a 0
SUV::SUV()
{
    capcarga = 0;
}

// Destructor
SUV::~SUV()
{
    // No requiere limpieza especial
}

// Metodo: setCapCarga()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide capacidad de carga en kilogramos
// SALIDA: Asigna capcarga
void SUV::setCapCarga(){
    cout<<"ingrese la capacidad de carga del vehiculo (en kg): ";
    cin>>capcarga;
}

// Metodo: setPrecioCompra() - Especializado para SUV
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioCompra)
// PROCESO: Llama al metodo base, luego agrega 7% (preciocompra * 1.07)
// SALIDA: Modifica preciocompra con incremento de 7%
void SUV::setPrecioCompra(){
    Vehiculo::setPrecioCompra();
    preciocompra = preciocompra + (preciocompra * 0.07);
}

// Metodo: setPrecioVenta() - Especializado para SUV
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioVenta)
// PROCESO: Llama al metodo base, luego agrega 20% de ganancia
// SALIDA: Modifica precioventa con incremento de 20%
void SUV::setPrecioVenta(){
    Vehiculo::setPrecioVenta();
    precioventa = precioventa + (precioventa * 0.2);
}

// Metodo: setGanancias()
// ENTRADA: compra (precio de compra), venta (precio de venta)
// PROCESO: Calcula ganancias = venta - compra
// SALIDA: Asigna ganancias
void SUV::setGanancias(long long compra, long long venta){
    ganancias = venta - compra;
}

// Metodo: getCapCarga()
// ENTRADA: Ninguna
// SALIDA: Retorna capacidad de carga del SUV
int SUV::getCapCarga(){ return capcarga; }
string SUV::getInfo(){
    return Vehiculo::getInfo() + "\nCapacidad De Carga: " + to_string(capcarga);
}

