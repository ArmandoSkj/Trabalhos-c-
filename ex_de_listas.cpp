#include <iostream>
#include <list>

using namespace std;

int main() {
    list <int> numeros = {} ;
    int n;
    int mult = 1;

    cout << "Diz me um numero a tua escolha: ";
    cin >> n;

    for (int i=1; i <= n; i++) {
        numeros.push_back(i);
    }

    for (int num : numeros) {
        mult *= num;
    }   
    

    cout << "\nO resultado é: " << mult;

    return 0;
}