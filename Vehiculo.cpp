/*
====================================================================
IMPLEMENTACION: Vehiculo.cpp
PROPOSITO: Implementacion de especificaciones del motor y precios
           Clase intermedia que implementa setters/getters comunes 
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Vehiculo.h"
#include "iostream"
using namespace std;

// Constructor: Inicializa atributos del motor a valores por defecto
Vehiculo::Vehiculo()
{
    cilindraje = 0;
    potenciamotor = 0;
    color = "";
    velocidadmax = 0;
}

// Destructor
Vehiculo::~Vehiculo()
{
    // No requiere limpieza especial
}

// Metodo: setCilindraje()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide cilindraje en cc (centimetros cubicos)
// SALIDA: Asigna cilindraje
void Vehiculo::setCilindraje(){
    cout<<"ingrese el cilindraje del vehiculo: ";
    cin>>cilindraje;
}

// Metodo: setPotenciaMotor()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide potencia en caballos de fuerza (hp)
// SALIDA: Asigna potenciamotor
void Vehiculo::setPotenciaMotor(){
    cout<<"ingrese la potencia del moto (caballos de fuerza): ";
    cin>>potenciamotor;
}
void Vehiculo::setColor(){
    fflush(stdin);
    cout<<"Ingrese el color del vehiculo: ";
    getline(cin,color);
}

// Metodo: setVelocidadMax()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide velocidad maxima en km/h
// SALIDA: Asigna velocidadmax
void Vehiculo::setVelocidadMax(){
    cout<<"ingrese la velocidad maxima del vehiculo: ";
    cin>>velocidadmax;
}

// Metodo: setPrecioCompra()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide precio de compra (base para calculo de ganancias)
// SALIDA: Asigna preciocompra (atributo protegido)
void Vehiculo::setPrecioCompra(){
    cout<<"ingrese el precio de compra del vehiculo: ";
    cin>>preciocompra;
}

// Metodo: setPrecioVenta()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide precio de venta (precio final al cliente)
// SALIDA: Asigna precioventa (atributo protegido)
void Vehiculo::setPrecioVenta(){
    cout<<"ingrese el precio de venta del vehiculo: ";
    cin>>precioventa;
}

// Metodo: setGanancias()
// ENTRADA: compra (precio de compra), venta (precio de venta)
// PROCESO: Calcula ganancias = venta - compra
// SALIDA: Asigna ganancias (atributo protegido)
void Vehiculo::setGanancias(long long compra, long long venta){
    ganancias = venta - compra;
}

// GETTERS - Retornan especificaciones del motor y precios
double Vehiculo::getCilindraje(){ return cilindraje; }
long Vehiculo::getPotenciaMotor(){ return potenciamotor; }
string Vehiculo::getColor(){ return color; }
int Vehiculo::getVelocidadMax(){ return velocidadmax; }
long long Vehiculo::getPrecioCompra(){ return preciocompra; }
long long Vehiculo::getPrecioVenta(){ return precioventa; }
long long Vehiculo::getGanancias(){ return ganancias; }

// Metodo: getInfo()
// ENTRADA: Ninguna
// PROCESO: Concatena info base de AutomovilesImporte con datos del motor
// SALIDA: String con toda la informacion del vehiculo formateada
string Vehiculo::getInfo(){
    return AutomovilesImporte::getInfo() + "\nCilindraje = " + to_string(cilindraje) + "\nPotencia Motor: " + to_string(potenciamotor) + "\nColor = " + color 
    + "\nPrecio De Compra = " + to_string(preciocompra) + "\nPrecio De Venta = " + to_string(precioventa) + "\nGanancias = " + to_string(ganancias);
}