
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> numeros;
     int numero;
    int soma = 0;

    cout << "Escreva quaisqueres numeros (0 para terminar):" << "\n";

     do {
        cin >> numero;
        cout << "Numero escolhido: " << numero << "\n";
        soma = soma + numero;

        if (numero != 0) {
            numeros.push_back(numero);
        }

    } while (numero != 0);

    cout << "\nA soma dos numeros e: " << soma << endl;

    return 0;
}
