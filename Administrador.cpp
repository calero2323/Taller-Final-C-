/*
====================================================================
IMPLEMENTACION: Administrador.cpp
PROPOSITO: Implementacion de metodos para datos del administrador
NOTA: nombre y apellido son PUBLIC (defecto de encapsulacion)
      Considerar cambiar a private en futuras versiones
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Administrador.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa valores por defecto
Administrador::Administrador()
{
    nombre =  "";
    apellido = "";
    usuario =  "";
    contrasena = "";
    edad = 0;
}

// Destructor
Administrador::~Administrador()
{
    // No requiere limpieza especial
}

// Metodo: setNombre()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide nombre usando getline
// SALIDA: Asigna nombre (PUBLIC - DEFECTO)
void Administrador::setNombre(){
    fflush(stdin);
    cout<<"Ingrese Su Nombre: ";
    getline(cin,nombre);
}

// Metodo: setApellido()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide apellido usando getline
// SALIDA: Asigna apellido (PUBLIC - DEFECTO)
void Administrador::setApellido(){
    fflush(stdin);
    cout<<"Ingrese Su Apellido: ";
    getline(cin,apellido);
}

// Metodo: setUsuario()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide usuario para login usando getline
// SALIDA: Asigna usuario (privado)
void Administrador::setUsuario(){
    fflush(stdin);
    cout<<"Ingrese Su Usuario Para La Cuenta De Administrador: ";
    getline(cin, usuario);
}

// Metodo: setContrasena()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide contrasena para login usando getline
// SALIDA: Asigna contrasena (privada)
void Administrador::setContrasena(){
    fflush(stdin);
    cout<<"Ingrese Su Contrasena Para La Cuenta De Administrador: ";
    getline(cin, contrasena);
}

// Metodo: setEdad()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide edad del administrador
// SALIDA: Asigna edad (privada)
void Administrador::setEdad(){
    cout<<"Ingrese Su Edad: ";
    cin>>edad;
}

// GETTERS - Retornan datos del administrador
// Metodo: getNombre()
// SALIDA: Retorna nombre del administrador
string Administrador::getNombre(){ return nombre; }

// Metodo: getApellido()
// SALIDA: Retorna apellido del administrador
string Administrador::getApellido(){ return apellido; }

// Metodo: getUsuario()
// SALIDA: Retorna usuario para autenticacion
string Administrador::getUsuario(){ return usuario; }

// Metodo: getContrasena()
// SALIDA: Retorna contrasena para autenticacion
string Administrador::getContrasena(){ return contrasena; }

// Metodo: getEdad()
// SALIDA: Retorna edad del administrador
int Administrador::getEdad(){ return edad; }
