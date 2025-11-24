/*
====================================================================
IMPLEMENTACION: Financiero.cpp
PROPOSITO: Implementacion de metodos para empleados del area financiera
HERENCIA: Extiende Administrador (hereda nombre, apellido, edad)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Financiero.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa valores por defecto
Financiero::Financiero()
{
    codfinanciero = sueldo = 0;
    usuario = contrasena = "";
}

// Destructor
Financiero::~Financiero()
{
    // No requiere limpieza especial
}

// Metodo: setUsuario()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide usuario del auxiliar financiero
// SALIDA: Asigna usuario (privado)
void Financiero::setUsuario(){
    fflush(stdin);
    cout<<"Ingrese El Usuario Del Auxiliar Financiero: ";
    getline(cin, usuario);
}

// Metodo: setContrasena()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide contrasena del auxiliar financiero
// SALIDA: Asigna contrasena (privada)
void Financiero::setContrasena(){
    fflush(stdin);
    cout<<"Ingrese La Contrasena Del Auxiliar Financiero: ";
    getline(cin, contrasena);
}

// Metodo: setSueldo()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide sueldo base del auxiliar financiero
// SALIDA: Asigna sueldo (protegido)
void Financiero::setSueldo(){
    cout<<"Ingrese El Sueldo Del Auxiliar Financiero: ";
    cin>>sueldo;
}

// Metodo: setCodFinanciero()
// ENTRADA: codigo (codigo generado en main)
// PROCESO: Asigna codigo unico al financiero
// SALIDA: Modifica codfinanciero
void Financiero::setCodFinanciero(int codigo){ codfinanciero = codigo; }

// GETTERS - Retornan datos del financiero
string Financiero::getUsuario(){ return usuario; }
string Financiero::getContrasena(){ return contrasena; }
int Financiero::getCodFinanciero(){ return codfinanciero; }
long long Financiero::getSueldo(){ return sueldo; }
