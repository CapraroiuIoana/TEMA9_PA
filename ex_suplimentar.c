#include <stdio.h>

#define N 8          // Avem 8 orase pe harta noastra
#define INF 1000000   // O valoare foarte mare care tine locul "infinitului"

// Aceasta functie cauta orasul nevizitat care este cel mai aproape de sursa
int minDistance(int dist[], int vizitat[]) {
    int min = INF;    // Incepem cautarea de la infinit
    int min_index = -1;

    for (int i = 0; i < N; i++) {
        // Daca orasul i nu e vizitat si distanta pana la el e mai mica decat ce am gasit pana acum
        if (vizitat[i] == 0 && dist[i] < min) {
            min = dist[i];
            min_index = i; // Retinem indexul orasului cel mai apropiat
        }
    }
    return min_index; // Il trimitem inapoi algoritmului pentru a fi explorat
}

// Functie care afiseaza numele oraselor in ordinea corecta a drumului
void afiseazaDrum(int parinte[], int nod, char orase[][20]) {
    // Daca am ajuns la nodul de start (care nu are parinte)
    if (parinte[nod] == -1) {
        printf("%s", orase[nod]);
        return;
    }
    // Mergem recursiv la "tatal" nodului curent
    afiseazaDrum(parinte, parinte[nod], orase);
    // La intoarcere, afisam sageata si orasul curent
    printf(" -> %s", orase[nod]);
}

// Algoritmul principal Dijkstra
void dijkstra(int graf[N][N], int start, int final, char orase[][20]) {
    int dist[N];     // Aici tinem distanta minima de la start la fiecare oras
    int vizitat[N];  // Marcam cu 1 daca am terminat de explorat un oras
    int parinte[N];  // Retinem orasul anterior pentru a reconstrui traseul

    // Setam starea initiala a sistemului
    for (int i = 0; i < N; i++) {
        dist[i] = INF;    // Initial, nu stim drumul catre niciun oras
        vizitat[i] = 0;   // Toate orasele sunt neexplorate
        parinte[i] = -1;  // Nu avem nicio ruta stabilita inca
    }

    // Punctul de plecare are distanta 0
    dist[start] = 0;

    // Repetam procesul pentru a trece prin toate orasele
    for (int count = 0; count < N - 1; count++) {
        // Alegem cel mai bun oras nevizitat (cel mai apropiat)
        int u = minDistance(dist, vizitat);

        if (u == -1) break; // Daca nu mai gasim orase accesibile, ne oprim

        vizitat[u] = 1; // Marcam orasul curent ca vizitat/procesat

        // Verificam toti vecinii orasului curent 'u'
        for (int v = 0; v < N; v++) {
            // Actualizam distanta pana la vecinul 'v' daca:
            // 1. v nu a fost vizitat
            // 2. Exista drum direct intre u si v (graf[u][v] != 0)
            // 3. Drumul prin u este mai scurt decat drumul stiut anterior
            if (!vizitat[v] && graf[u][v] != 0 && dist[u] + graf[u][v] < dist[v]) {
                dist[v] = dist[u] + graf[u][v]; // Notam noua distanta mai mica
                parinte[v] = u;                 // Notam ca am ajuns la 'v' trecand prin 'u'
            }
        }
    }

    // Afisarea rutei finale si a costului
    printf("Ruta minima de la %s la %s este:\n", orase[start], orase[final]);
    afiseazaDrum(parinte, final, orase);
    printf("\nDistanta totala: %d km\n", dist[final]);
    printf("--------------------------------------------------\n");
}

int main() {
    // Tabelul cu numele oraselor
    char orase[N][20] = {
        "Timisoara", "Cluj-Napoca", "Sibiu", "Iasi",
        "Brasov", "Bucuresti", "Constanta", "Craiova"
    };

    // Harta propriu-zisa: distanta intre orase (0 inseamna ca nu sunt vecine direct)
    int graf[N][N] = {
        {  0, 319, 271,   0,    0, 550,   0, 336 }, // Timisoara
        {319,   0, 176, 480,    0,   0,   0,   0 }, // Cluj-Napoca
        {271, 176,   0, 460,  120, 200,   0,   0 }, // Sibiu
        {  0, 480, 460,   0,  300,   0, 400,   0 }, // Iasi
        {  0,   0, 120, 300,    0, 170, 200,   0 }, // Brasov
        {550,   0, 200,   0,  170,   0, 250, 235 }, // Bucuresti
        {  0,   0,   0, 400,  200, 250,   0,   0 }, // Constanta
        {336,   0,   0,   0,    0, 235,   0,   0 }  // Craiova
    };


    dijkstra(graf, 0, 6, orase); // 1. Timisoara (0) -> Constanta (6)
    dijkstra(graf, 7, 3, orase); // 2. Craiova (7) -> Iasi (3)
    dijkstra(graf, 6, 1, orase); // 3. Constanta (6) -> Cluj-Napoca (1)

    return 0;
}