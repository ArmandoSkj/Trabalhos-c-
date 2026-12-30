#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    string pratos[5] = {"Big Mac", "McChicken", "Cheeseburger", "McNuggets", "Happy Meal"};
    
    vector<string> pedidos;
    int opcao = 0;

    while (opcao != 4) {
        cout << "\n--- MCDONALD'S ---\n";
        cout << "1. Novo Pedido\n";
        cout << "2. Pedido Satisfeito\n";
        cout << "3. Ver Lista de Pedidos\n";
        cout << "4. Sair\n";
        cout << "Opcao: ";
        cin >> opcao;

        if (opcao == 1) {
            cout << "\nEscolha o prato:\n";
            for (int i = 0; i < 5; i++) {
                cout << i + 1 << ". " << pratos[i] << "\n";
            }
            
            int escolha;
            cin >> escolha;

            if (escolha >= 1 && escolha <= 5) {
                pedidos.push_back(pratos[escolha - 1]); 
                cout << "Pedido adicionado!\n";
            } else {
                cout << "Prato invalido.\n";
            }
        } 
        else if (opcao == 2) {
            if (pedidos.empty()) {
                cout << "\nNao ha pedidos na fila.\n";
            } else {
                cout << "\nCozinha: " << pedidos[0] << " esta pronto e saiu!\n";
                pedidos.erase(pedidos.begin());
            }
        } 
        else if (opcao == 3) {
            if (pedidos.empty()) {
                cout << "\nLista vazia.\n";
            } else {
                cout << "\nPedidos em espera:\n";
                for (int i = 0; i < pedidos.size(); i++) {
                    cout << i + 1 << " - " << pedidos[i] << "\n";
                }
            }
        }
    }

    cout << "Programa encerrado.\n";
    return 0;
}
