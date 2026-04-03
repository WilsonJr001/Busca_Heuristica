#include <climits>
#include <iostream>
using namespace std;

struct Vizinho
{
    int idCidade;
    int custo;
    Vizinho *prox;
};

struct Cidade
{
    string nome;
    int heuristica;
    Vizinho *comeco_lista;
};

struct Estrada
{
    int idCidadeOrigem;
    int idCidadeDestino;
    int custo;
};

enum ID_Cidade
{
    ARAD,
    BUCHAREST,
    CRAIOVA,
    DROBETA,
    EFORIE,
    FAGARAS,
    GIURGIU,
    HIRSOVA,
    IASI,
    LUGOJ,
    MEHADIA,
    NEAMT,
    ORADEA,
    PITESTI,
    RIMNICU_VILCEA,
    SIBIU,
    TIMISOARA,
    URZICENI,
    VASLUI,
    ZERIND,
    TOTAL_CIDADES
};

const Estrada conexoes[] = {
    {ARAD, ZERIND, 75},
    {ARAD, SIBIU, 140},
    {ARAD, TIMISOARA, 118},
    {ZERIND, ORADEA, 71},
    {ORADEA, SIBIU, 151},
    {SIBIU, FAGARAS, 99},
    {SIBIU, RIMNICU_VILCEA, 80},
    {TIMISOARA, LUGOJ, 111},
    {LUGOJ, MEHADIA, 70},
    {MEHADIA, DROBETA, 75},
    {DROBETA, CRAIOVA, 120},
    {CRAIOVA, RIMNICU_VILCEA, 146},
    {CRAIOVA, PITESTI, 138},
    {RIMNICU_VILCEA, PITESTI, 80},
    {PITESTI, BUCHAREST, 101},
    {FAGARAS, BUCHAREST, 211},
    {GIURGIU, BUCHAREST, 90},
    {HIRSOVA, URZICENI, 98},
    {URZICENI, VASLUI, 142},
    {VASLUI, IASI, 92},
    {IASI, NEAMT, 87},
    {URZICENI, BUCHAREST, 85},
    {EFORIE, HIRSOVA, 86}};

const int numConexoes = sizeof(conexoes) / sizeof(conexoes[0]);

const string nomesCidades[] = {
    "Arad", "Bucharest", "Craiova", "Drobeta", "Eforie", "Fagaras", "Giurgiu", "Hirsova",
    "Iasi", "Lugoj", "Mehadia", "Neamt", "Oradea", "Pitesti", "Rimnicu Vilcea", "Sibiu",
    "Timisoara", "Urziceni", "Vaslui", "Zerind"};

const int heuristicasCidades[] = {
    366, 0, 160, 242, 161, 176, 77, 151,
    226, 244, 241, 234, 380, 100, 193, 253, 
    329, 80, 199, 374
};

void adicionarVizinho(Cidade mapa[], int idCidade, int idVizinho, int custo)
{
    Vizinho *novoVizinho = new Vizinho;
    novoVizinho->idCidade = idVizinho;
    novoVizinho->custo = custo;
    novoVizinho->prox = mapa[idCidade].comeco_lista;
    mapa[idCidade].comeco_lista = novoVizinho;
}

void configuraMapa(Cidade mapa[])
{
    for (int i = 0; i < 20; i++)
    {
        mapa[i].nome = nomesCidades[i];
        mapa[i].heuristica = heuristicasCidades[i];
        mapa[i].comeco_lista = nullptr;
    }

    for (int i = 0; i < numConexoes; i++)
    {
        adicionarVizinho(mapa, conexoes[i].idCidadeOrigem, conexoes[i].idCidadeDestino, conexoes[i].custo);
        adicionarVizinho(mapa, conexoes[i].idCidadeDestino, conexoes[i].idCidadeOrigem, conexoes[i].custo);
    }
}

void imprimeCaminho(int cidadePai[], int idDestino, Cidade mapa[]) {
    if(cidadePai[idDestino] != -1){
        imprimeCaminho(cidadePai, cidadePai[idDestino], mapa);
        cout << " -> ";
    }
    cout << mapa[idDestino].nome;
}

void limpaMapa(Cidade mapa[]){
    for(int i = 0; i < TOTAL_CIDADES; i++){
        Vizinho *vizinhoAtual = mapa[i].comeco_lista;
        while(vizinhoAtual != nullptr){
            Vizinho *temp = vizinhoAtual;
            vizinhoAtual = vizinhoAtual->prox;
            delete temp;
        }
        mapa[i].comeco_lista = nullptr;
    }
}

void buscaGulosa(Cidade mapa[], int idInicio, int idDestino){
    cout << "Iniciando busca Gulosa: " <<endl;

    int atual = idInicio;
    bool visitado[TOTAL_CIDADES] = {false};


    while (atual != idDestino)
    {
        visitado[atual] = true;
        cout << mapa[atual].nome << " -> ";

        Vizinho *vizinnhoAtual = mapa[atual].comeco_lista;
        int proximo = -1;
        int menorHeuristica;

        while (vizinnhoAtual != nullptr)
        {
            if (!visitado[vizinnhoAtual->idCidade])
            {
                if (proximo == -1 || mapa[vizinnhoAtual->idCidade].heuristica < menorHeuristica)
                {
                    proximo = vizinnhoAtual->idCidade;
                    menorHeuristica = mapa[vizinnhoAtual->idCidade].heuristica;
                }
            }
            vizinnhoAtual = vizinnhoAtual->prox;
        }
        atual = proximo;

        if(proximo == -1){
            cout << endl << "Falha ao encontrar caminho!" << endl;
            return;
        }
    }

    cout << mapa[idDestino].nome << " (Chegou ao destino!)" << endl;
}

void buscaAEstrela(Cidade mapa[], int idInicio, int idDestino){
    cout << "Iniciando busca A*: " <<endl;

    int custoG[TOTAL_CIDADES];
    int custoF[TOTAL_CIDADES];
    int cidadePai[TOTAL_CIDADES];
    bool visitado[TOTAL_CIDADES] = {false};
    bool naFronteira[TOTAL_CIDADES] = {false};

    for(int i = 0; i < TOTAL_CIDADES; i++){
        custoG[i] = INT_MAX;
        custoF[i] = INT_MAX;
        cidadePai[i] = -1;
    }
    custoG[idInicio] = 0;
    custoF[idInicio] = mapa[idInicio].heuristica;
    naFronteira[idInicio] = true;

    while(true){
        int atual = -1;
        int menorF = INT_MAX;

        for(int i = 0; i < TOTAL_CIDADES; i++){
            if(naFronteira[i] && custoF[i] < menorF){
                menorF = custoF[i];
                atual = i;
            }
        }
        if(atual == -1){
            cout << endl << "Falha ao encontrar caminho!" << endl;
            return;
        }

        if(atual == idDestino){
            imprimeCaminho(cidadePai, idDestino, mapa);
            cout << " (Chegou ao destino!)" << endl;
            return;
        }

        naFronteira[atual] = false;
        visitado[atual] = true;

        Vizinho *vizinnhoAtual = mapa[atual].comeco_lista;
        while (vizinnhoAtual != nullptr){
            int idVizinho = vizinnhoAtual->idCidade;

            if(!visitado[idVizinho]){
                int custoTentativaG = custoG[atual] + vizinnhoAtual->custo;

                if(custoTentativaG  < custoG[idVizinho]){
                    cidadePai[idVizinho] = atual;
                    custoG[idVizinho] = custoTentativaG;
                    custoF[idVizinho] = custoTentativaG + mapa[idVizinho].heuristica;
                    naFronteira[idVizinho] = true;
                }
            }
            vizinnhoAtual = vizinnhoAtual->prox;
        }
    }

}

int main()
{
    Cidade mapa[20]; // o indice do vetor representa o id da cidade

    configuraMapa(mapa);
    cout << "Mapa configurado com sucesso!" << endl;

    buscaGulosa(mapa, ARAD, BUCHAREST);
    cout << endl;
    buscaAEstrela(mapa, ARAD, BUCHAREST);
    cout << endl;
    buscaGulosa(mapa, PITESTI, LUGOJ);
    cout << endl;
    buscaAEstrela(mapa, PITESTI, LUGOJ);

    limpaMapa(mapa);

    return 0;
}