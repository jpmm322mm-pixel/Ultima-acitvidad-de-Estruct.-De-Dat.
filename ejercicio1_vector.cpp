/*
 * Estructura de Datos 2026-2 OL-A
 * Ejercicio 1: Arreglo unidimensional (vector)
 * Estudiante: Jean Méndez   C.I.: 32.332.323
 * Ingeniería de Sistemas - Politécnico Santiago Mariño, sede Barcelona
 */
#include <iostream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <climits>
using namespace std;

// Lee una linea y la acepta SOLO si es un entero valido dentro de [min, max].
// Rechaza letras, decimales, simbolos, vacio y desbordamiento.
int leerEntero(const string &mensaje, int min, int max) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {          // fin de entrada (Ctrl+Z / Ctrl+D)
            cout << "\nEntrada finalizada. Saliendo.\n";
            exit(1);
        }
        // quitar espacios al inicio y al final
        size_t ini = linea.find_first_not_of(" \t\r\n");
        size_t fin = linea.find_last_not_of(" \t\r\n");
        if (ini == string::npos) {
            cout << "  [Error] No ingreso nada. Intente de nuevo.\n";
            continue;
        }
        linea = linea.substr(ini, fin - ini + 1);

        char *resto;
        errno = 0;
        long valor = strtol(linea.c_str(), &resto, 10);

        if (*resto != '\0') {
            cout << "  [Error] \"" << linea << "\" no es un numero entero valido. Intente de nuevo.\n";
        } else if (errno == ERANGE || valor < min || valor > max) {
            cout << "  [Error] El valor debe estar entre " << min << " y " << max << ". Intente de nuevo.\n";
        } else {
            return (int)valor;
        }
    }
}

void imprimirArreglo(const int arr[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) cout << arr[i] << (i < n - 1 ? ", " : " ");
    cout << "]\n";
}

// Ordenamiento burbuja. ascendente = true (menor a mayor), false (mayor a menor)
void ordenar(int arr[], int n, bool ascendente) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool intercambiar = ascendente ? arr[j] > arr[j + 1] : arr[j] < arr[j + 1];
            if (intercambiar) {
                int aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }
    }
}

int main() {
    cout << "=== EJERCICIO 1: ARREGLO UNIDIMENSIONAL ===\n\n";

    int n = leerEntero("Cantidad de elementos (N): ", 1, 100);

    int *original = new int[n];
    for (int i = 0; i < n; i++) {
        original[i] = leerEntero("Elemento [" + to_string(i + 1) + "]: ", INT_MIN, INT_MAX);
    }

    // Copias para no alterar el arreglo original
    int *asc = new int[n];
    int *desc = new int[n];
    for (int i = 0; i < n; i++) { asc[i] = original[i]; desc[i] = original[i]; }
    ordenar(asc, n, true);
    ordenar(desc, n, false);

    // Promedio, mayor y menor
    long long suma = 0;
    int mayor = original[0], menor = original[0];
    for (int i = 0; i < n; i++) {
        suma += original[i];
        if (original[i] > mayor) mayor = original[i];
        if (original[i] < menor) menor = original[i];
    }
    double promedio = (double)suma / n;

    cout << "\n--- RESULTADOS ---\n";
    cout << "Arreglo original:            "; imprimirArreglo(original, n);
    cout << "Ordenado (menor a mayor):    "; imprimirArreglo(asc, n);
    cout << "Ordenado (mayor a menor):    "; imprimirArreglo(desc, n);
    cout << "Promedio:                    " << promedio << "\n";
    cout << "Elemento mayor:              " << mayor << "\n";
    cout << "Elemento menor:              " << menor << "\n";

    delete[] original;
    delete[] asc;
    delete[] desc;
    return 0;
}
