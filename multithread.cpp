#include <iostream>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <omp.h>     // OpenMP
#include <vector>

using namespace std;

int main() {
    const int N = 50000000;
    vector<int> A(N), B(N), C(N);

    // Semilla para números aleatorios
    srand(time(NULL));

    // valores aleatorios
    for (int i = 0; i < N; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }

    // secuencial para comparacion de tiempos
    double inicio = omp_get_wtime();

    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
    }

    double fin = omp_get_wtime();
    cout << "Tiempo secuencial: " << fin - inicio << " segundos" << endl;


    // en paralelo
    double inicio_p = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
    }

    double fin_p = omp_get_wtime();
    cout << "Tiempo paralelo: " << fin_p - inicio_p << " segundos" << endl;

    // Imprimir los primeros 10 valores para comprobar
    cout << "A\tB\tC (A+B)" << endl;
    for (int i = 0; i < 10; i++) {
        cout << A[i] << "\t" << B[i] << "\t" << C[i] << endl;
    }

    return 0;
}
