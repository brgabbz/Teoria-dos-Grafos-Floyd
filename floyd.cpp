#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Uso correto: " << argv[0] << " <arquivo_entrada.txt> <arquivo_saida.txt>" << endl;
        return 1;
    }

    string arquivoEntrada = argv[1];
    string arquivoSaida = argv[2];

    ifstream entrada(arquivoEntrada);
    if (!entrada.is_open()) {
        cerr << "Erro ao abrir o arquivo de entrada: " << arquivoEntrada << endl;
        return 1;
    }

    int V, A;
    if (!(entrada >> V >> A)) {
        cerr << "Quantidade de vertices e arestas maior que a entrada." << endl;
        return 1;
    }

    vector<vector<int>> dist(V, vector<int>(V, INF));
    for (int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }

    for (int i = 0; i < A; i++) {
        int o, d, peso;
        if (entrada >> o >> d >> peso) {
            if (o >= 0 && o < V && d >= 0 && d < V) {
                dist[o][d] = peso;
                // dist[d][o] = peso;
            }
        }
    }
    entrada.close();

    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    ofstream saida(arquivoSaida);
    if (!saida.is_open()) {
        cerr << "Erro ao criar o arquivo de saída: " << arquivoSaida << endl;
        return 1;
    }

    saida << "==================================================\n";
    saida << "  MATRIZ DE CAMINHOS MÍNIMOS (FLOYD-WARSHALL)     \n";
    saida << "==================================================\n\n";
    
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                saida << setw(6) << "INF";
            } else {
                saida << setw(6) << dist[i][j];
            }
        }
        saida << "\n";
    }
    saida.close();

    cout << "Sucesso: O algoritmo foi executado e os resultados salvos em '" << arquivoSaida << "'." << endl;
    return 0;
}