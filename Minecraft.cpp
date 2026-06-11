#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() 
{
    srand(time(0));

    const int TAM = 16;
    char mapa[TAM][TAM];
    int gravetos = 0, pedras = 0, frutas = 0, animais = 0, arvores = 0;
    
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            int sorteio = rand() % 100;
            if      (sorteio < 15) mapa[i][j] = 'G';
            else if (sorteio < 30) mapa[i][j] = 'P';
            else if (sorteio < 40) mapa[i][j] = 'F';
            else if (sorteio < 50) mapa[i][j] = 'A';
            else if (sorteio < 65) mapa[i][j] = 'T';
            else                   mapa[i][j] = '.';
        }
    }

    int JogadorLinha = 8, JogadorColuna = 8;
    mapa[JogadorLinha][JogadorColuna] = '@';

    int objetivo, dificuldade;
    cout << "Escolha seu objetivo:\n1. Luz e Calor (4 gravetos e 2 pedras)\n2. Comida (1 fruta e 3 animais)\n3. Construcao (8 pedras e 4 arvores)\n";
    cin >> objetivo;

    cout << "Escolha a dificuldade:\n1. Facil (5 vidas)\n2. Medio (3 vidas)\n3. Dificil (1 vida)\n";
    cin >> dificuldade;

    int vidas = (dificuldade == 1) ? 5 : (dificuldade == 2) ? 3 : 1;
    bool jogando = true;

    while (jogando) {
        cout << "\nINVENTARIO: Vidas= " << vidas << " | Gravetos= " << gravetos 
             << " | Pedras= " << pedras << " | Frutas= " << frutas 
             << " | Animais= " << animais << " | Arvores= " << arvores << "\n\n";

        for (int i = 0; i < TAM; i++) {
            for (int j = 0; j < TAM; j++) cout << mapa[i][j] << " ";
            cout << "\n";
        }

        char movimento;
        cout << "\nMover (w=cima, s=baixo, a=esquerda, d=direita): ";
        cin >> movimiento;

        mapa[JogadorLinha][JogadorColuna] = '.';

        if      (movimento == 'w' && JogadorLinha > 0)       JogadorLinha--;
        else if (movimento == 's' && JogadorLinha < TAM - 1) JogadorLinha++;
        else if (movimento == 'a' && JogadorColuna > 0)       JogadorColuna--;
        else if (movimento == 'd' && JogadorColuna < TAM - 1) JogadorColuna++;

        char item = mapa[JogadorLinha][JogadorColuna];

        if (item != '.') {
            string nomeItem = (item == 'G') ? "um graveto" : (item == 'P') ? "uma pedra" : 
                              (item == 'F') ? "uma fruta"  : (item == 'A') ? "um animal" : "uma arvore";
            
            cout << "Você encontrou " << nomeItem << "! Coletar? (s/n): ";
            char resposta;
            cin >> resposta;

            if (resposta == 's') {
                if      (item == 'G') gravetos++;
                else if (item == 'P') pedras++;
                else if (item == 'F') frutas++;
                else if (item == 'A') animais++;
                else if (item == 'T') arvores++;
            } 
            else {
                bool ignorouImportante = false;
                if (objetivo == 1 && (item == 'G' || item == 'P')) ignorouImportante = true;
                if (objetivo == 2 && (item == 'F' || item == 'A')) ignorouImportante = true;
                if (objetivo == 3 && (item == 'P' || item == 'T')) ignorouImportante = true;

                if (ignorouImportante) {
                    vidas--;
                    cout << "Voce ignorou o item e perdeu uma vida! Vidas restantes: " << vidas << "\n";
                }
            }
        }

        mapa[JogadorLinha][JogadorColuna] = '@';

        if ((objetivo == 1 && gravetos >= 4 && pedras >= 2) ||
            (objetivo == 2 && frutas >= 1 && animais >= 3)  ||
            (objetivo == 3 && pedras >= 8 && arvores >= 4)  || 
            (vidas <= 0)) {
            jogando = false;
        }
    }

    if (vidas <= 0) cout << "\nGame Over! Você perdeu todas as suas vidas.\n";
    else             cout << "\nParabens! Voce alcançou seu objetivo!\n";

    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) cout << mapa[i][j] << " ";
        cout << "\n";
    }

    return 0;
}