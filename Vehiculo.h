/*
====================================================================
CLASE: Vehiculo
PROPOSITO: Clase intermedia que agrega especificaciones tecnicas del motor
           Extiende AutomovilesImporte con cilindraje, potencia, color, velocidad
HERENCIA: Hereda de AutomovilesImporte, es base para Sedan/SUV/Deportivo
POLIMORFISMO: Implementa setPrecioCompra/setPrecioVenta para calculo especifico
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef VEHICULO_H
#define VEHICULO_H
#include <iostream>
using namespace std;
#include "AutomovilesImporte.h"

class Vehiculo : public AutomovilesImporte
{
    public:
        Vehiculo();  // Constructor
        virtual ~Vehiculo();

        // ESPECIFICACIONES DEL MOTOR
        void setCilindraje();       // Pide cilindraje en cc (volumen desplazado)
        void setPotenciaMotor();    // Pide potencia en caballos de fuerza (hp)
        void setColor();            // Pide color del vehiculo
        void setVelocidadMax();     // Pide velocidad maxima en km/h

        // PRECIOS (Implementacion especifica de vehiculo)
        void setPrecioCompra();     // Calcula precio de compra con especificaciones
        void setPrecioVenta();      // Calcula precio de venta basado en formula
        void setGanancias(long long, long long); // Calcula ganancias (venta - compra)

        // GETTERS para obtener especificaciones del motor
        double getCilindraje();
        long getPotenciaMotor();
        string getColor();
        int getVelocidadMax();
        
        // GETTERS para obtener precios y ganancias
        long long getPrecioCompra();
        long long getPrecioVenta();
        long long getGanancias();
        
        // Retorna informacion completa del vehiculo
        string getInfo();
        

    protected:

    private:
        double cilindraje;
        long potenciamotor;
        string color;
        int velocidadmax;
};

#endif // VEHICULO_H
