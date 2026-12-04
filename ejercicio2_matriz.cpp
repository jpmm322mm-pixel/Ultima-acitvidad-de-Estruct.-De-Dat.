/*
 * Estructura de Datos 2026-2 OL-A
 * Ejercicio 2: Matriz 3x3
 * Estudiante: Jean Méndez   C.I.: 32.332.323
 * Ingeniería de Sistemas - Politécnico Santiago Mariño, sede Barcelona
 */
#include <iostream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <climits>
using namespace std;

const int F = 3;
const int C = 3;

// Lee una linea y la acepta SOLO si es un entero valido dentro de [min, max].
int leerEntero(const string &mensaje, int min, int max) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            cout << "\nEntrada finalizada. Saliendo.\n";
            exit(1);
        }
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


void imprimirMatriz(const int m[F][C]) {
    for (int i = 0; i < F; i++) {
        cout << "  | ";
        for (int j = 0; j < C; j++) {
            cout.width(8);
            cout << m[i][j] << " ";
        }
        cout << "|\n";
    }
}

void imprimirArreglo(const int arr[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) cout << arr[i] << (i < n - 1 ? ", " : " ");
    cout << "]\n";
}

int main() {
    cout << "=== EJERCICIO 2: MATRIZ 3x3 ===\n\n";

    int matriz[F][C];
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < C; j++) {
            matriz[i][j] = leerEntero("Elemento [" + to_string(i + 1) + "][" + to_string(j + 1) + "]: ",
                                      INT_MIN, INT_MAX);
        }
    }

    // Matriz ordenada de menor a mayor: se pasa a un arreglo lineal de 9
    // elementos, se ordena (burbuja) y se vuelve a colocar fila por fila.
    int lineal[F * C];
    int k = 0;
    for (int i = 0; i < F; i++)
        for (int j = 0; j < C; j++)
            lineal[k++] = matriz[i][j];

    for (int i = 0; i < F * C - 1; i++) {
        for (int j = 0; j < F * C - i - 1; j++) {
            if (lineal[j] > lineal[j + 1]) {
                int aux = lineal[j];
                lineal[j] = lineal[j + 1];
                lineal[j + 1] = aux;
            }
        }
    }

    int ordenada[F][C];
    k = 0;
    for (int i = 0; i < F; i++)
        for (int j = 0; j < C; j++)
            ordenada[i][j] = lineal[k++];

    // Suma total y diagonales (arreglos independientes)
    long long suma = 0;
    int diagPrincipal[F];
    int diagSecundaria[F];
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < C; j++) suma += matriz[i][j];
        diagPrincipal[i] = matriz[i][i];
        diagSecundaria[i] = matriz[i][C - 1 - i];
    }

    cout << "\n--- RESULTADOS ---\n";
    cout << "Matriz original:\n";
    imprimirMatriz(matriz);
    cout << "\nMatriz ordenada (menor a mayor):\n";
    imprimirMatriz(ordenada);
    cout << "\nSuma de todos los elementos: " << suma << "\n";
    cout << "Diagonal principal:  "; imprimirArreglo(diagPrincipal, F);
    cout << "Diagonal secundaria: "; imprimirArreglo(diagSecundaria, F);

    return 0;
}
