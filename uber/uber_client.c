#include "uber.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define N 8  // Total de autos (debe coincidir con el servidor)

// Calcular distancia entre dos puntos
float calcular_distancia(Posicion a, Posicion b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return sqrt(dx*dx + dy*dy);
}

// Función para cliente pasajero
void modo_pasajero(CLIENT *clnt) {
    Posicion origen, destino;
    
    // Generar posiciones aleatorias
    srand(time(NULL));
    origen.x = rand() % 51;
    origen.y = rand() % 51;
    destino.x = rand() % 51;
    destino.y = rand() % 51;
    
    printf("Pasajero: Origen (%d,%d) -> Destino (%d,%d)\n", 
           origen.x, origen.y, destino.x, destino.y);
    
    // Solicitar viaje
    InfoAuto *auto_asignado = solicitarviaje_1(&origen, clnt);
    
    if(auto_asignado == NULL) {
        printf("No se pudo encontrar un auto disponible\n");
        return;
    }
    
    // Mostrar información del auto asignado
    char *tipo_str;
    switch(auto_asignado->tipo) {
        case 0: tipo_str = "UberPlanet"; break;
        case 1: tipo_str = "UberXL"; break;
        case 2: tipo_str = "UberBlack"; break;
        default: tipo_str = "Desconocido";
    }
    
    printf("Auto asignado: %s (%s)\n", auto_asignado->placa, tipo_str);
    printf("Posición del auto: (%d,%d), Tarifa: $%.2f/km\n", 
           auto_asignado->pos.x, auto_asignado->pos.y, auto_asignado->tarifa);
    
    // Calcular distancia y costo del viaje
    float distancia = calcular_distancia(origen, destino);
    float costo = distancia * auto_asignado->tarifa;
    
    printf("Distancia del viaje: %.2f km, Costo: $%.2f\n", distancia, costo);
    
    // Simular viaje (sleep proporcional a la distancia)
    printf("Viajando...\n");
    sleep((int)distancia);
    
    // Terminar viaje - CORREGIDO: Asignar memoria para el string
    TerminarViajeArgs args;
    args.pos_final = destino;
    args.costo = costo;
    
    // Asignar memoria para la placa
    args.placa = (char *)malloc(7 * sizeof(char));
    if (args.placa == NULL) {
        fprintf(stderr, "Error: No se pudo asignar memoria para la placa\n");
        return;
    }
    strcpy(args.placa, auto_asignado->placa);
    
    terminarviaje_1(&args, clnt);
    
    // Liberar memoria
    free(args.placa);
    
    printf("Viaje completado!\n");
}

void modo_administrador(CLIENT *clnt) {
    printf("Modo administrador iniciado (Ctrl+C para salir)\n");
    
    while(1) {
        InfoServicio *estado = estadoservicio_1(NULL, clnt);
        
        if(estado == NULL) {
            printf("Error al obtener estado del servicio\n");
        } else {
            printf("\n=== ESTADO ACTUAL DEL SERVICIO ===\n");
            printf("Viajes realizados: %d\n", estado->viajesRealizados);
            printf("Autos libres: %d/%d\n", estado->autosLibres, N);
            printf("Ganancia total: $%.2f\n", estado->ganancia);
            printf("===================================\n");
        }
        
        sleep(2);  // Esperar 2 segundos entre consultas
    }
}

int
main (int argc, char **argv)
{
    CLIENT *clnt;
    char *host;

    if (argc < 2) {
        printf ("Uso: %s <pasajero|admin> [host]\n", argv[0]);
        exit (1);
    }

    host = (argc > 2) ? argv[2] : "localhost";

    // Crear cliente RPC
    clnt = clnt_create (host, UBERPROG, UBERVERS, "tcp");
    if (clnt == NULL) {
        clnt_pcreateerror (host);
        exit (1);
    }

    // Ejecutar según el modo
    if (strcmp(argv[1], "pasajero") == 0) {
        modo_pasajero(clnt);
    } else if (strcmp(argv[1], "admin") == 0) {
        modo_administrador(clnt);
    } else {
        fprintf(stderr, "Modo no válido: %s\n", argv[1]);
        fprintf(stderr, "Usar 'pasajero' o 'admin'\n");
        exit(1);
    }

    clnt_destroy (clnt);
    exit (0);
}