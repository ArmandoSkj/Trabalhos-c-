#include <iostream>
#include <list>
#include <string>

using namespace std;

int main() {
    list<string> pedidos;
    int opcao = 0;
    int escolhaPrato = 0;

    while (opcao != 4) {
        cout << "\n----- MENU -----\n\n";
        cout << "1. Fazer pedido novo\n";
        cout << "2. Pedido satisfeito (Cozinha)\n";
        cout << "3. Ver lista de pedidos\n";
        cout << "4. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << "\n";

        if (opcao == 1) {
            cout << "--- EMENTA DO RESTAURANTE ---\n";
            cout << "1 - Hamburger de Kebab\n";
            cout << "2 - Prego no Prato\n";
            cout << "3 - Massa esparguete a bolonhesa\n";
            cout << "4 - Picanha\n";
            cout << "5 - Bacalhau a braz\n";
            cout << "Escolha o numero do prato: ";
            cin >> escolhaPrato;

            switch (escolhaPrato) {
                case 1:
                    pedidos.push_back("Hamburger de Kebab");
                    cout << "-> Pedido adicionado: Hamburger de Kebab\n";
                    break;
                case 2:
                    pedidos.push_back("Prego no Prato");
                    cout << "-> Pedido adicionado: Prego no Prato\n";
                    break;
                case 3:
                    pedidos.push_back("Massa esparguete a bolonhesa");
                    cout << "-> Pedido adicionado: Massa esparguete a bolonhesa\n";
                    break;
                case 4:
                    pedidos.push_back("Picanha");
                    cout << "-> Pedido adicionado: Picanha\n";
                    break;
                case 5:
                    pedidos.push_back("Bacalhau a braz");
                    cout << "-> Pedido adicionado: Bacalhau a braz\n";
                    break;
                default:
                    cout << "Opcao de prato invalida!\n";
                    break;
            }
        }
        else if (opcao == 2) {
            if (pedidos.empty()) {
                cout << "Nao existem pedidos pendentes na cozinha!\n";
            } else {
                cout << "CHEF: O prato '" << pedidos.front() << "' esta pronto e foi entregue!\n";
                pedidos.pop_front();
            }
        }
        else if (opcao == 3) {
            cout << "--- LISTA DE PEDIDOS PENDENTES ---\n";
            if (pedidos.empty()) {
                cout << "A lista de pedidos esta vazia.\n";
            } else {
                int posicao = 1;
                for (const string& prato : pedidos) {
                    cout << posicao << ". " << prato << "\n";
                    posicao++;
                }
            }
        }
        else if (opcao == 4) {
            cout << "A encerrar o programa do restaurante...\n";
        }
        else {
            cout << "Opcao invalida. Tente novamente.\n";
        }
    }

    return 0;
}
