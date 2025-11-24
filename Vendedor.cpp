/*
====================================================================
IMPLEMENTACION: Vendedor.cpp
PROPOSITO: Implementacion de metodos para empleados vendedores
HERENCIA: Extiende Administrador (hereda nombre, apellido, edad)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Vendedor.h"

// Constructor: Inicializa valores por defecto
Vendedor::Vendedor()
{
    usuario = contrasena = "";
    codvendedor = sueldo = 0;
}

// Destructor
Vendedor::~Vendedor()
{
    // No requiere limpieza especial
}

// Metodo: setUsuario()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide usuario del vendedor
// SALIDA: Asigna usuario (privado)
void Vendedor::setUsuario(){
    fflush(stdin);
    cout<<"Ingrese El Usuario Del Vendedor: ";
    getline(cin, usuario);
}

// Metodo: setContrasena()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide contrasena del vendedor
// SALIDA: Asigna contrasena (privada)
void Vendedor::setContrasena(){
    fflush(stdin);
    cout<<"Ingrese La Contrasena Del Vendedor: ";
    getline(cin, contrasena);
}

// Metodo: setSueldo()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide sueldo base del vendedor
// SALIDA: Asigna sueldo (privado)
void Vendedor::setSueldo(){
    cout<<"Ingrese El Sueldo Del Vendedor: ";
    cin>>sueldo;
}

// Metodo: setCodVendedor()
// ENTRADA: codigo (codigo generado en main)
// PROCESO: Asigna codigo unico al vendedor
// SALIDA: Modifica codvendedor
void Vendedor::setCodVendedor(int codigo){
    codvendedor = codigo;
}

// GETTERS - Retornan datos del vendedor
string Vendedor::getUsuario(){ return usuario;}
string Vendedor::getContrasena(){ return contrasena; }
int Vendedor::getCodVendedor(){ return codvendedor; }
long long Vendedor::getSueldo(){ return sueldo; }