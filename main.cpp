#include <iostream>
using namespace std;

struct Vizinho{
    int id_cidade;
    int custo;
    Vizinho* prox;
};

struct Cidade{
    string nome;
    int heuristica;
    Vizinho* comeco_lista;

};

struct Estrada{
    int idCidadeOrigem;
    int idCidadeDestino;
    int custo;
};

enum ID_Cidade {
    ARAD, BUCHAREST, CRAIOVA, DROBETA, EFORIE, FAGARAS, GIURGIU, HIRSOVA, 
    IASI, LUGOJ, MEHADIA, NEAMT, ORADEA, PITESTI, RIMNICU_VILCEA, SIBIU, 
    TIMISOARA, URZICENI, VASLUI, ZERIND, TOTAL_CIDADES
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
    {RIMNICU_VILCEA,PITESTI ,80 },
    {PITESTI ,BUCHAREST ,101 },
    {FAGARAS ,BUCHAREST ,211 },
    {GIURGIU ,BUCHAREST ,90 },
    {HIRSOVA ,URZICENI ,98 },
    {URZICENI ,VASLUI ,142 },
    {VASLUI ,IASI ,92 },
    {IASI ,NEAMT ,87 },
    {URZICENI ,BUCHAREST ,85 },
    {EFORIE ,HIRSOVA ,86 }
};

const int numConexoes = sizeof(conexoes) / sizeof(conexoes[0]);

const string nomesCidades[]={
    "Arad", "Bucharest", "Craiova", "Drobeta", "Eforie", "Fagaras", "Giurgiu", "Hirsova",
    "Iasi", "Lugoj", "Mehadia", "Neamt", "Oradea", "Pitesti", "Rimnicu Vilcea", "Sibiu",
    "Timisoara", "Urziceni", "Vaslui", "Zerind"
};

const int heuristicasCidades[] = {
    366, 0, 160, 242, 161, 176, 77, 151,
    226, 244, 241, 234, 380, 100, 253,
    329, 80, 199, 374
};



void adicionarVizinho(Cidade mapa[], int idCidade, int idVizinho, int custo){
    Vizinho* novoVizinho = new Vizinho;
    novoVizinho->id_cidade = idVizinho;
    novoVizinho->custo = custo;
    novoVizinho->prox = mapa[idCidade].comeco_lista;
    mapa[idCidade].comeco_lista = novoVizinho;
}

void configuraMapa(Cidade mapa[]){
    for(int i = 0;i < 20; i++){
        mapa[i].nome = nomesCidades[i];
        mapa[i].heuristica = heuristicasCidades[i];
        mapa[i].comeco_lista = nullptr;
    }

    for(int i = 0; i < numConexoes; i++){
        adicionarVizinho(mapa, conexoes[i].idCidadeOrigem, conexoes[i].idCidadeDestino, conexoes[i].custo);
        adicionarVizinho(mapa, conexoes[i].idCidadeDestino, conexoes[i].idCidadeOrigem, conexoes[i].custo);
    }

}



int main(){
    Cidade mapa[20]; // o indice do vetor representa o id da cidade

    for(int i = 0; i < 20; i++)
        mapa[i].comeco_lista = nullptr;

    return 0;
}