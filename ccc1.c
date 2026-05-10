#include <stdio.h>   // Pour printf()
#include <stdlib.h>  // Pour malloc(), free(), rand() et srand()
#include <time.h>    // Pour time(NULL) (graine aléatoire)
#include <math.h>    // Pour INFINITY (l'infini) et sqrt() (racine carrée)

#define N 1000  // Nombre de drones dans l'essaim (constante modifiable facilement)

// Structure représentant un drone dans l'espace 3D
struct drone {
    int id;     // Numéro unique du drone (de 1 à N)
    float x;    // Position sur l'axe X
    float y;    // Position sur l'axe Y
    float z;    // Position sur l'axe Z (altitude)
};

// --------------------------------------------------------------
// Génère N drones avec des positions aléatoires (entre 0 et 999)
// --------------------------------------------------------------
void genererDrones(struct drone *essaim) {
    for (int i = 0; i < N; i++) {
        (essaim + i)->id = i + 1;                    // L'ID commence à 1
        (essaim + i)->x = rand() % 1000;             // Coordonnée X aléatoire
        (essaim + i)->y = rand() % 1000;             // Coordonnée Y aléatoire
        (essaim + i)->z = rand() % 1000;             // Coordonnée Z aléatoire
    }
}

// --------------------------------------------------------------
// Calcule le carré de la distance entre deux drones
// (on évite la racine carrée pour économiser du temps de calcul)
// --------------------------------------------------------------
float distance(struct drone a, struct drone b) {
    float dx = a.x - b.x;   // Différence sur X
    float dy = a.y - b.y;   // Différence sur Y
    float dz = a.z - b.z;   // Différence sur Z
    return dx * dx + dy * dy + dz * dz;  // Retourne la distance au carré
}

// --------------------------------------------------------------
// Échange deux drones dans un tableau (par échange direct des structures)
// --------------------------------------------------------------
void echange(struct drone *a, struct drone *b) {
    struct drone temp = *a;  // Sauvegarde temporaire du premier drone
    *a = *b;                 // Copie le second dans le premier
    *b = temp;               // Copie la sauvegarde dans le second
}

// --------------------------------------------------------------
// Partition utilisée par le tri rapide (quick sort)
// Place tous les drones avec x <= pivot à gauche, les autres à droite
// --------------------------------------------------------------
int partitionner(struct drone *essaim, int debut, int fin) {
    struct drone pivot;               // Valeur pivot (dernier drone)
    int j = debut - 1;                // Indice de fin de la zone des petits
    pivot = *(essaim + fin);          // Le pivot est le dernier élément

    for (int i = debut; i < fin; i++) {
        // Comparaison sur la coordonnée X uniquement
        if ((essaim + i)->x <= pivot.x) {
            j++;                       // On agrandit la zone des petits
            echange((essaim + j), (essaim + i));  // On échange
        }
    }
    // On place le pivot à sa position finale (entre petits et grands)
    echange((essaim + j + 1), (essaim + fin));
    return j + 1;  // Retourne l'indice du pivot
}

// --------------------------------------------------------------
// Tri rapide (quick sort) des drones selon leur coordonnée X
// --------------------------------------------------------------
void quicksort(struct drone *essaim, int debut, int fin) {
    if (debut < fin) {                                 // Cas de base : segment vide
        int pi = partitionner(essaim, debut, fin);    // Indice du pivot
        quicksort(essaim, debut, pi - 1);             // Trie la partie gauche
        quicksort(essaim, pi + 1, fin);               // Trie la partie droite
    }
}

// --------------------------------------------------------------
// Recherche naïve (force brute) de la distance minimale entre drones
// Complexité : O(n²) → utilisée uniquement pour les petits groupes (n ≤ 3)
// --------------------------------------------------------------
float distanceMinimale(struct drone *debut, int n) {
    float min = INFINITY;  // On initialise avec l'infini

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {           // Comparaison deux à deux
            float D = distance(*(debut + i), *(debut + j));
            if (D < min) {
                min = D;                            // Nouveau minimum trouvé
            }
        }
    }
    return min;
}

// --------------------------------------------------------------
// Algorithme "diviser pour régner" : plus proches paires de drones
// Complexité : O(n log n) après tri
// --------------------------------------------------------------
float PairProches(struct drone *debut, int n) {
    // Cas de base : si 3 drones ou moins, on utilise la méthode naïve
    if (n <= 3) {
        return distanceMinimale(debut, n);
    }

    int mid = n / 2;                       // Indice du milieu
    struct drone *gauche = debut;          // Moitié gauche
    int nb_droneG = mid;                   // Taille de la gauche
    struct drone *droite = debut + mid;    // Moitié droite
    int nb_droneD = n - mid;               // Taille de la droite

    // Appels récursifs sur les deux moitiés
    float dg = PairProches(gauche, nb_droneG);
    float dr = PairProches(droite, nb_droneD);

    // d = la plus petite distance trouvée dans les deux moitiés
    float d = (dg < dr) ? dg : dr;

    // On récupère le point médian pour la "bande de jonction"
    struct drone midPoint = *(debut + mid);

    // Bande verticale (strip) : drones dont |x - midPoint.x| < sqrt(d)
    struct drone strip[n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        float dx = (debut + i)->x - midPoint.x;
        if (dx * dx < d) {                // Comparaison avec d sans sqrt()
            strip[j] = *(debut + i);
            j++;
        }
    }

    // On vérifie les paires dans la bande (au maximum 7 voisins)
    for (int i = 0; i < j; i++) {
        for (int k = i + 1; k < j && k < i + 7; k++) {
            float dist = distance(strip[i], strip[k]);
            if (dist < d) {
                d = dist;                // Mise à jour du minimum
            }
        }
    }

    return d;  // Retourne la distance minimale (au carré)
}

// --------------------------------------------------------------
// Programme principal
// --------------------------------------------------------------
int main() {
    srand(time(NULL));  // Initialise le générateur aléatoire

    struct drone *essaim;  // Pointeur vers l'essaim (tableau dynamique)

    // Allocation dynamique de la mémoire pour N drones
    essaim = malloc(N * sizeof(struct drone));
    if (essaim == NULL) {
        printf("Erreur allocation mémoire\n");
        return 1;  // Quitte le programme avec une erreur
    }

    // 1. Génération des drones aléatoires
    genererDrones(essaim);

    // 2. Tri selon la coordonnée X (nécessaire pour l'algorithme diviser/régner)
    quicksort(essaim, 0, N - 1);

    // 3. Calcul de la distance minimale (au carré)
    float minDist = PairProches(essaim, N);

    // 4. Affichage de la distance réelle (racine carrée)
    printf("Distance minimale entre deux drones = %f\n", sqrt(minDist));

    // 5. Libération de la mémoire
    free(essaim);

    return 0;  // Fin normale du programme
}
