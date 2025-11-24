/*
====================================================================
CLASE: Fechas
PROPOSITO: Manejar fechas de forma segura con validacion
           Utilizada para: fecha de importacion de vehiculos
                          fecha de nacimiento de clientes
METODOS: setFecha() - pide fecha interactiva con validacion
         getFecha() - retorna la fecha como string (dd/mm/yyyy)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/

#ifndef FECHAS_H
#define FECHAS_H
#include <iostream>
using namespace std;

class Fechas
{
    int dia, mes, anio; // Variables que almacenan dia, mes y anio por separado
    public:
        Fechas();  // Constructor por defecto: inicializa en 0
        Fechas(int d, int m, int a);  // Constructor con parametros
        virtual ~Fechas();

        // METODO: setFecha(string)
        // ENTRADA: string con mensaje a mostrar al usuario
        // PROCESO: Pide interactivamente dia, mes, anio con validacion
        //          Valida: dia (1-31), mes (1-12), anio (>= 1900)
        // SALIDA: Almacena los valores en las variables privadas
        void setFecha(string);
        
        // METODO: setFecha(int, int, int)
        // ENTRADA: dia, mes, anio como parametros
        // PROCESO: Asigna directamente sin validacion
        // SALIDA: Almacena los valores
        void setFecha(int d, int m, int a);
        
        // METODO: getFecha()
        // ENTRADA: ninguna
        // SALIDA: Retorna la fecha formateada como "dd/mm/yyyy"
        string getFecha();
        
    protected:

    private:
};

#endif // FECHAS_H
