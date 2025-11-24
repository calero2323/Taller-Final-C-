/*
====================================================================
CLASE: SUV
PROPOSITO: Especializacion de Vehiculo para autos tipo SUV (Utilitarios)
           Agrega capacidad de carga como atributo especifico
HERENCIA: Hereda de Vehiculo
PRECIOS: 
  - Compra: Precio Importe * 1.07 (7% incremento)
  - Venta: Precio Compra * 1.20 (20% ganancia)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef SUV_H
#define SUV_H
#include <iostream>
using namespace std;

#include "Vehiculo.h"

class SUV: public Vehiculo
{
    public:
        SUV();  // Constructor
        virtual ~SUV();  // Destructor
        
        // ATRIBUTO ESPECIFICO DEL SUV
        void setCapCarga();  // Pide capacidad de carga en kg

        // PRECIOS ESPECIALIZADOS PARA SUV
        // SUV tiene incremento +7% en compra, +20% en venta
        void setPrecioCompra();   // precio_compra = base * 1.07
        void setPrecioVenta();    // precio_venta = precio_compra * 1.20
        void setGanancias(long long, long long);  // Calcula ganancia = venta - compra

        // GETTER para obtener capacidad de carga
        int getCapCarga();
        
        // Retorna informacion completa del SUV
        string getInfo();

    protected:

    private:
        int capcarga;  // Capacidad de carga del SUV en kilogramos
};

#endif // SUV_H
