
//#include "pch.h"
#include <iostream>   // Librería para entrada y salida estándar (cout)
#include <omp.h>      // Librería para usar OpenMP (paralelismo)


#define N 10000    // 
#define chunk 1000
#define mostrar 20

/*
// Constantes del programa
#define N 1000        // Tamaño de los arreglos
#define chunk 100     // Tamaño de los bloques de trabajo para OpenMP
#define mostrar 10    // Cantidad de elementos a imprimir
*/


// Prototipo de la función que imprime un arreglo
void imprimeArreglo(float *d);

int main()
{
    // Mensaje inicial
    std::cout << "Sumando Arreglos en Paralelo!\n";

    // Declaración de tres arreglos de tipo float
    float a[N], b[N], c[N];

    // Variable para los ciclos
    int i;

    // Inicialización de los arreglos a y b
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;           // Arreglo a: múltiplos de 10
        b[i] = (i + 3) * 5;    // Arreglo b: fórmula con decimales
    }

    // Variable que define el tamaño del bloque para OpenMP
    int pedazos = chunk;

    // Región paralela: el ciclo for se ejecuta con múltiples hilos
    #pragma omp parallel for \
        shared(a, b, c, pedazos) private(i) \
        schedule(static, pedazos)
    for (i = 0; i < N; i++)
    {
        // Cada hilo suma una parte del arreglo
        c[i] = a[i] + b[i];
    }

    // Impresión de los primeros valores del arreglo a
    std::cout << "Imprimiendo los primeros " << mostrar
              << " valores del arreglo a:\n";
    imprimeArreglo(a);

    // Impresión de los primeros valores del arreglo b
    std::cout << "Imprimiendo los primeros " << mostrar
              << " valores del arreglo b:\n";
    imprimeArreglo(b);

    // Impresión de los primeros valores del arreglo c (resultado)
    std::cout << "Imprimiendo los primeros " << mostrar
              << " valores del arreglo c:\n";
    imprimeArreglo(c);

    return 0; // Fin del programa
}

// Función que imprime los primeros "mostrar" elementos de un arreglo
void imprimeArreglo(float *d)
{
    // Recorre desde la posición 0 hasta mostrar - 1
    for (int x = 0; x < mostrar; x++)
    {
        std::cout << d[x] << " - ";  // Imprime cada valor
    }

    // Salto de línea al final
    std::cout << std::endl;
}
