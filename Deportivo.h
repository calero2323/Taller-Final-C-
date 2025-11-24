/*
====================================================================
CLASE: Deportivo
PROPOSITO: Especializacion de Vehiculo para autos tipo Deportivo (performance)
           Agrega aceleracion y numero de cambios como atributos especificos
HERENCIA: Hereda de Vehiculo
PRECIOS: 
  - Compra: Precio Importe * 1.12 (12% incremento, mayor valor)
  - Venta: Precio Compra * 1.30 (30% ganancia, mayor margen)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef DEPORTIVO_H
#define DEPORTIVO_H
#include <iostream>
using namespace std;

#include "Vehiculo.h"

class Deportivo:public Vehiculo
{
    public:
        Deportivo();  // Constructor
        virtual ~Deportivo();  // Destructor

        // ATRIBUTOS ESPECIFICOS DEL DEPORTIVO
        void setAceleracion();  // Pide tiempo de aceleracion 0-100 km/h en segundos
        void setCambios();      // Pide numero de cambios (velocidades) de la transmision

        // PRECIOS ESPECIALIZADOS PARA DEPORTIVO
        // Deportivo tiene incremento +12% en compra, +30% en venta (mayor valor)
        void setPrecioCompra();   // precio_compra = base * 1.12
        void setPrecioVenta();    // precio_venta = precio_compra * 1.30
        void setGanancias(long long, long long);  // Calcula ganancia = venta - compra

        // GETTERS para obtener especificaciones deportivas
        int getAceleracion();  // Retorna tiempo de aceleracion
        int getCambios();      // Retorna numero de cambios
        
        // Retorna informacion completa del vehiculo deportivo
        string getInfo();

    protected:

    private:
        int aceleracion;  // Tiempo de aceleracion 0-100 km/h en segundos
        int cambios;      // Numero de cambios de la transmision
};

#endif // DEPORTIVO_H
