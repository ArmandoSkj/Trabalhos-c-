#include <iostream>
#include <list>

using namespace std;

int main() {
    int numero;
    int multiplicacao = 1;
    list<int> numeros = {};
    
        cout << "\nDigite um numero: ";
        cin >> numero;
        
        
        for(int i = numero; i > 0; i--) {
            numeros.push_back(i);
        }

         for(int num : numeros) {
            multiplicacao *= num;
        } 

        cout << "O resultado da multiplicação de todos os numeros entre " << numero << " e o 0 é: " << multiplicacao;

    return 0;
}