#include <stdio.h>

#define MAX_OYENTES 100
#define NUM_CANCIONES 10

// Función para leer votos
int leerVotos(int votos[MAX_OYENTES][3]) 
{
    int i = 0;
    while (i < MAX_OYENTES) 
    {
        printf("Oyente %d: ", i);
        scanf("%d", &votos[i][0]);
        if (votos[i][0] == -1) break;
        scanf("%d %d", &votos[i][1], &votos[i][2]);
        i++;
    }
    return i; // número de oyentes registrados
}
// Función para calcular puntos por canción
void calcularPuntosCanciones(int votos[MAX_OYENTES][3], int numOyentes, int canciones[NUM_CANCIONES]) 
{
    for (int i = 0; i < NUM_CANCIONES; i++) canciones[i] = 0;
    for (int i = 0; i < numOyentes; i++) 
    {
        canciones[votos[i][0]] += 3;
        canciones[votos[i][1]] += 2;
        canciones[votos[i][2]] += 1;
    }
}
// Función para encontrar las dos canciones más votadas
void mejoresCanciones(int canciones[NUM_CANCIONES], int *primera, int *segunda) 
{
    *primera = 0; *segunda = 1;
    for (int i = 0; i < NUM_CANCIONES; i++) 
    {
        if (canciones[i] > canciones[*primera]) 
        {
            *segunda = *primera;
            *primera = i;
        } 
        else 
          if (canciones[i] > canciones[*segunda] && i != *primera) 
          {
            *segunda = i;
          }
    }
}
// Función para calcular puntos de cada oyente
void calcularPuntosOyentes(int votos[MAX_OYENTES][3], int numOyentes, int primera, int segunda, int puntosOyentes[MAX_OYENTES]) {
    for (int i = 0; i < numOyentes; i++) 
    {
        puntosOyentes[i] = 0;
        int tienePrimera = 0, tieneSegunda = 0;
        for (int j = 0; j < 3; j++) 
        {
            if (votos[i][j] == primera) tienePrimera = 1;
            if (votos[i][j] == segunda) tieneSegunda = 1;
        }
        if (tienePrimera) puntosOyentes[i] += 30;
        if (tieneSegunda) puntosOyentes[i] += 20;
        if (tienePrimera && tieneSegunda) puntosOyentes[i] += 10;
    }
}
// Función para encontrar el oyente ganador
int ganadorOyente(int puntosOyentes[MAX_OYENTES], int numOyentes) 
{
    int ganador = 0;
    for (int i = 1; i < numOyentes; i++) 
    {
        if (puntosOyentes[i] > puntosOyentes[ganador]) 
        {
            ganador = i;
        }
    }
    return ganador;
}

int main() 
{
    int votos[MAX_OYENTES][3];
    int canciones[NUM_CANCIONES];
    int puntosOyentes[MAX_OYENTES];
    int numOyentes, primera, segunda, ganador;

    // 1. Leer votos
    numOyentes = leerVotos(votos);
    // 2. Calcular puntos por canción
    calcularPuntosCanciones(votos, numOyentes, canciones);
    // 3. Determinar canciones más votadas
    mejoresCanciones(canciones, &primera, &segunda);
    // Mostrar resultados de canciones
    printf("\nResultados por canción:\n");
    for (int i = 0; i < NUM_CANCIONES; i++) 
    {
        printf("Canción %d: %d votos\n", i, canciones[i]);
    }
    printf("1ª canción más votada: %d\n", primera);
    printf("2ª canción más votada: %d\n", segunda);
    // 4. Calcular puntos de oyentes
    calcularPuntosOyentes(votos, numOyentes, primera, segunda, puntosOyentes);
    // Mostrar puntos de oyentes
    printf("\nPuntos de oyentes:\n");
    for (int i = 0; i < numOyentes; i++) 
    {
        printf("Oyente %d: %d puntos\n", i, puntosOyentes[i]);
    }
    // 5. Determinar ganador
    ganador = ganadorOyente(puntosOyentes, numOyentes);
    printf("\nGanador: el oyente número %d\n", ganador);

  return 0;
}
