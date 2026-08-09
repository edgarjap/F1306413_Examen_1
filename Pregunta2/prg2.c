#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#define tamano 15

//---------------------------------------------------------------------------------
int contarDivisores(int num) {       // funcio contar divisores positivos de numero
    if (num == 0) return 0; 
    int valor = abs(num);
    int contador = 0;
    
    for (int i = 1; i <= valor; i++) {
        if (valor % i == 0) {
            contador++;
        }
    }  
    return contador;
}
//--------------------------------------------------------------------------------
bool esPrimo(int num) {              // función si numero es primo
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    
    int valor = abs(num);
    for (int i = 3; i <= sqrt(valor); i += 2) {
        if (valor % i == 0) {
            return false;
        }
    }
    return true;
}
//-----------------------------------------------------------------------------
bool esSemiprimo(int num) {            // funcion si número es semiprimo
    if (num <= 1) return false;  
    int valor = abs(num);
    int factores = 0;
    int temp = valor;
    
    for (int i = 2; i <= temp; i++) {           // cuenta factores primos
        while (temp % i == 0) {
            factores++;
            temp /= i;
            if (factores > 2) return false;
        }
    }
    
    return (factores == 2);
}
// int valor = abs(num); // probando abs
//-------------------------------------------
const char* clasificarNumero(int num) {           // función que clasifica el numero
    if (num == 0) return "Indefinido";
    
    int valor = abs(num);
    int cantidadDivisores = contarDivisores(num);
    
    if (valor == 1) {
        return "No es primo ni compuesto";
    } else if (esPrimo(num)) {
        return "Primo";
    } else if (esSemiprimo(num)) {
        return "Semiprimo";
    } else {
        return "Compuesto";
    }
}
//--------------------------------------------------------------------------------------
int main() {
    
    int arreglo[tamano] = {0};  // declara el arreglo con todos lo elementos en 0
    
    printf("Ingrese 15 valores enteros:\n");  // solicita al usuario el ingreso de 15 elementos
    for (int i = 0; i < tamano; i++) {
        printf("Elemento [%d]: ", i);
        scanf("%d", &arreglo[i]);
    }
    
    printf("El arreglo es:\n");     // imprime el resultado
    for (int i = 0; i < tamano; i++) {      // determina y muestra los resultados para cada elemento
        int num = arreglo[i];
        int cantidadDivisores = contarDivisores(num);
        const char* clasificacion = clasificarNumero(num);
        printf("\t\t%d\t\t%d\t\t%s\n",num, cantidadDivisores, clasificacion);
    }     

    return 0;
}