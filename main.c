#include <stdio.h>
#include <stdlib.h>
#include<time.h>
#include <math.h>
#define N 1000 //c est une constante globale
struct drone{
    int id;
    float x;
    float y;
    float z;};
void genererDrones(struct drone *essaim){
    for(int i=0 ; i<N ; i++){
        (essaim + i)->id = i + 1 ;
        (essaim + i)->x = rand() % 1000;
        (essaim + i)->y = rand() % 1000;
        (essaim + i)->z = rand() % 1000;}}
float distance(struct drone a, struct drone b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx*dx + dy*dy + dz*dz ;} 
void echange(struct drone *a , struct drone *b){
    struct drone temp = *a;
    *a = *b;
    *b = temp;}
int partitionner(struct drone *essaim ,int debut ,int fin){
    struct drone pivot;
    int j = debut - 1 ;
    pivot = *(essaim + fin);
    for (int i = debut ; i < fin ; i++) {
        if ((essaim + i)->x <= pivot.x) {
            j++;
            echange((essaim + j), (essaim + i));}}
    echange((essaim + j + 1), (essaim + fin));
    return j + 1;}
void quicksort(struct drone *essaim, int debut, int fin) {
    if (debut < fin) {
        int pi = partitionner(essaim, debut, fin);
        quicksort(essaim, debut, pi - 1);
        quicksort(essaim, pi + 1, fin);}} 
float distanceMinimale(struct drone *debut,int n){
    float min = INFINITY;
    for (int i=0 ; i<n ;i++){
        for(int j=i+1 ; j<n ; j++){
            float D = distance(*(debut+i),*(debut+j));
            if (D<min){
                min = D ;}}}
    return min;}
float PairProches(struct drone *debut, int n){
    if(n<=3){
        return distanceMinimale(debut, n);}
    int mid = n/2;
    struct drone *gauche = debut;
    int nb_droneG = mid;
    struct drone *droite = debut + mid;
    int nb_droneD = n - mid;
    float dg = PairProches(gauche , nb_droneG);
    float dr = PairProches(droite , nb_droneD);
    float d = (dg < dr)? dg : dr;
    struct drone midPoint = *(debut + mid);
    struct drone strip[n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        float dx = (debut + i)->x - midPoint.x;
        if (dx * dx < d) {
            strip[j] = *(debut + i);
            j++;}}
    for (int i = 0; i < j; i++) {
        for (int k = i + 1; k < j && k < i + 7; k++) {
            float dist = distance(strip[i], strip[k]);
            if (dist < d){
                d = dist;}}}
    return d;}
            
int main(){
    srand(time(NULL));
    struct drone *essaim;
    essaim = malloc(N * sizeof(struct drone));
    if (essaim == NULL){
        printf("Erreur allocation mémoire\n");
        return 1;}
    genererDrones(essaim);
    quicksort(essaim, 0, N - 1);
    float minDist = PairProches(essaim, N);
    printf("Distance minimale entre deux drones = %f\n", sqrt(minDist));
    free(essaim);
    return 0 ;
}
