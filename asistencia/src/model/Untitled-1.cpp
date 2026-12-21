#include <iostream>
#include <string>
using namespace std;
int BusquedaBinaria(int* datos, int n, int x) {
    int inicio = 0;
    int fin = n - 1;
    while (inicio <= fin) {
        int mitad = (inicio + fin) / 2;
        if (*(datos + mitad) == x) {
            return mitad;
        }
        if (*(datos + mitad) < x) {
            inicio = mitad + 1;
        } else {
            fin = mitad - 1;
        }
    }
    return -1;
}
int main() {
    const int N = 8;
    int codigos[N] = {200, 210, 220, 230,240, 250, 260, 270};
    string marcas[N] = {"Toyota", "Chevrolet", "Kia", "Hyundai","Mazda", "Nissan", "Ford","Honda"};
    double precios[N] = {18000, 15000, 16500, 19000, 21000, 17500, 22000, 20000};
    int codigo;
    cout << "Ingrese el codigo del vehiculo: ";
    cin >> codigo;
    int pos = BusquedaBinaria(codigos, N, codigo);
    if (pos != -1) {
        cout << "\nVehiculo encontrado\n";
        cout << "Marca: " << *(marcas + pos) << endl;
        cout << "Precio: $" << *(precios + pos) << endl;
    } else {
        cout << "\nVehiculo no encontrado\n";
    }

    return 0;
}
