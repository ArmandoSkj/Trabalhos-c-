#include <iostream>
#include <list>

using namespace std;

int lista (int numero1, int numero2){
    list <int> listaNum ;
    int soma {0};
    bool intermitentes = true;

    for (int i=numero1; i <= numero2; i++) {
        listaNum.push_back(i);
        //cout << i << "\n";
    }
    for (int num : listaNum) {
    }
    //cout << numeros.size();
    return 0;
}

int main() {
    int n1, n2;

    cout << "Digite o no.1: ";
    cin >> n1;
    cout << "Digite o no.2(Maior que o primeiro de preferencia): ";
    cin >> n2;

    lista(n1,n2);

    return 0;
}
