#include <stdio.h>
#include <stdlib.h>

#define MAX 100       // numar maxim de muchii / dimensiune maxima pentru vectori
#define INF 999999    // o valoare foarte mare, folosita ca "infinit"

// Structura Muchie retine o muchie din graf
typedef struct {
    int u;
    int v;
    int cost;
} Muchie;

// Vectorul muchii va retine toate muchiile citite din fisier
Muchie muchii[MAX];

// numarul total de muchii citite
int nrMuchii = 0;

// numarul total de noduri din graf
int nrNoduri = 15;


// Functia citeste muchiile din fisier CSV
void citireGraf(const char *fisier)
{
    // deschidem fisierul pentru citire
    FILE *f = fopen(fisier, "r");

    // verificam daca fisierul s-a deschis corect
    if(f == NULL)
    {
        printf("Eroare la deschiderea fisierului!\n");
        return;
    }

    // citim pana la finalul fisierului
    // fiecare linie trebuie sa aiba forma: u,v,cost
    while(fscanf(f, "%d,%d,%d",
                 &muchii[nrMuchii].u,
                 &muchii[nrMuchii].v,
                 &muchii[nrMuchii].cost) == 3)
    {
        // dupa ce citim o muchie, crestem numarul de muchii
        nrMuchii++;
    }

    // inchidem fisierul
    fclose(f);
}


// Functia afiseaza drumul folosind vectorul de parinti
void afisareDrum(int parent[], int nod)
{
    // daca nodul nu are parinte, inseamna ca am ajuns la sursa
    if(parent[nod] == -1)
    {
        printf("%d ", nod);
        return;
    }

    // mergem recursiv pana la inceputul drumului
    afisareDrum(parent, parent[nod]);

    // apoi afisam nodul curent
    printf("%d ", nod);
}


// Algoritmul Dijkstra
void dijkstra(int sursa, int destinatie)
{
    int dist[MAX];      // dist[i] = costul minim de la sursa la i
    int vizitat[MAX];   // vizitat[i] = 1 daca nodul a fost procesat
    int parent[MAX];    // parent[i] = nodul dinaintea lui i in drumul minim

    // initializare
    for(int i=1; i<=nrNoduri; i++)
    {
        dist[i] = INF;      // la inceput consideram toate distantele infinite
        vizitat[i] = 0;     // niciun nod nu este vizitat
        parent[i] = -1;     // niciun nod nu are parinte
    }

    // distanta de la sursa la ea insasi este 0
    dist[sursa] = 0;

    // repetam pentru toate nodurile
    for(int i=1; i<=nrNoduri; i++)
    {
        int min = INF;         // cea mai mica distanta gasita pana acum
        int nodCurent = -1;    // nodul ales la pasul curent

        // cautam nodul nevizitat cu distanta cea mai mica
        for(int j=1; j<=nrNoduri; j++)
        {
            if(!vizitat[j] && dist[j] < min)
            {
                min = dist[j];
                nodCurent = j;
            }
        }

        // daca nu mai gasim niciun nod accesibil, ne oprim
        if(nodCurent == -1)
            break;

        // marcam nodul ca vizitat
        vizitat[nodCurent] = 1;

        // "relaxam" muchiile care pleaca din nodul curent
        for(int j=0; j<nrMuchii; j++)
        {
            int u = muchii[j].u;
            int v = muchii[j].v;
            int cost = muchii[j].cost;

            // luam doar muchiile care pleaca din nodul curent
            if(u == nodCurent)
            {
                // daca drumul prin nodCurent este mai bun, actualizam
                if(dist[u] + cost < dist[v])
                {
                    dist[v] = dist[u] + cost;  // noul cost minim
                    parent[v] = u;             // retinem de unde am venit
                }
            }
        }
    }

    printf("\n===== DIJKSTRA =====\n");

    printf("Drum: ");
    afisareDrum(parent, destinatie);

    printf("\nCost total: %d\n", dist[destinatie]);
}


// Algoritmul Bellman-Ford
void bellmanFord(int sursa, int destinatie)
{
    int dist[MAX];     // dist[i] = costul minim de la sursa la i
    int parent[MAX];   // parent[i] = nodul anterior din drumul minim

    // initializare
    for(int i=1; i<=nrNoduri; i++)
    {
        dist[i] = INF;     // initial toate distantele sunt infinite
        parent[i] = -1;    // initial nu exista parinti
    }

    // distanta de la sursa la sursa este 0
    dist[sursa] = 0;

    // repetam de nrNoduri - 1 ori
    // asta este regula clasica Bellman-Ford
    for(int i=1; i<=nrNoduri-1; i++)
    {
        // parcurgem toate muchiile
        for(int j=0; j<nrMuchii; j++)
        {
            int u = muchii[j].u;
            int v = muchii[j].v;
            int cost = muchii[j].cost;

            // daca u este accesibil si putem imbunatati distanta spre v
            if(dist[u] != INF &&
               dist[u] + cost < dist[v])
            {
                dist[v] = dist[u] + cost;  // actualizam distanta minima
                parent[v] = u;             // retinem parintele
            }
        }
    }

    printf("\n===== BELLMAN-FORD =====\n");

    printf("Drum: ");
    afisareDrum(parent, destinatie);

    printf("\nCost total: %d\n", dist[destinatie]);
}


int main()
{
    int optiune;

    // utilizatorul alege ce graf vrea sa foloseasca
    printf("Alege graful:\n");
    printf("1. graf8.csv\n");
    printf("2. graf9.csv\n");

    scanf("%d", &optiune);

    // citim fisierul ales
    if(optiune == 1)
    {
        citireGraf("graf8.csv");
    }
    else
    {
        citireGraf("graf9.csv");
    }

    // alegem sursa si destinatia
    int sursa = 1;
    int destinatie = 15;

    // rulam Dijkstra
    dijkstra(sursa, destinatie);

    // rulam Bellman-Ford
    bellmanFord(sursa, destinatie);

    return 0;
}
