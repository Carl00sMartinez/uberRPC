#include "uber.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

#define N 8  // Total de autos

// Estructura para representar un auto
typedef struct {
    int disponible;
    Posicion pos;
    int tipo;  // 0: UberPlanet, 1: UberXL, 2: UberBlack
    float tarifa;
    char placa[7];
} Auto;

// Variables globales del servidor
Auto autos[N];
int viajesRealizados = 0;
float gananciaTotal = 0.0;

// Función para generar placas aleatorias
void generar_placa(char placa[7]) {
    for(int i = 0; i < 3; i++) 
        placa[i] = '0' + rand() % 10;
    for(int i = 3; i < 6; i++)
        placa[i] = 'A' + rand() % 26;
    placa[6] = '\0';
}

// Inicializar la flota de autos
void inicializar_autos() {
    srand(time(NULL));
    for(int i = 0; i < N; i++) {
        autos[i].disponible = 1;
        autos[i].pos.x = rand() % 51;
        autos[i].pos.y = rand() % 51;
        autos[i].tipo = rand() % 3;
        
        switch(autos[i].tipo) {
            case 0: autos[i].tarifa = 10.0; break;  // UberPlanet
            case 1: autos[i].tarifa = 15.0; break;  // UberXL  
            case 2: autos[i].tarifa = 25.0; break;  // UberBlack
        }
        
        generar_placa(autos[i].placa);
        
        printf("Auto %d: Placa %s, Tipo %d, Posición (%d,%d)\n", 
               i, autos[i].placa, autos[i].tipo, 
               autos[i].pos.x, autos[i].pos.y);
    }
}

// Calcular distancia entre dos puntos
float calcular_distancia(Posicion a, Posicion b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return sqrt(dx*dx + dy*dy);
}

InfoAuto *
solicitarviaje_1_svc(Posicion *argp, struct svc_req *rqstp)
{
    static InfoAuto resultado;
    int auto_encontrado = -1;
    float distancia_min = -1.0;
    
    printf("Solicitud de viaje desde (%d,%d)\n", argp->x, argp->y);
    
    // INICIALMENTE NULL
    resultado.placa = NULL;
    
    // Buscar auto disponible más cercano
    for(int i = 0; i < N; i++) {
        if(autos[i].disponible) {
            float distancia = calcular_distancia(autos[i].pos, *argp);
            if(auto_encontrado == -1 || distancia < distancia_min) {
                auto_encontrado = i;
                distancia_min = distancia;
            }
        }
    }
    
    if(auto_encontrado == -1) {
        printf("No hay autos disponibles\n");
        return NULL;
    }
    
    // Asignar memoria para la placa
    resultado.placa = (char *)malloc(7 * sizeof(char));
    if (resultado.placa == NULL) {
        fprintf(stderr, "Error: No se pudo asignar memoria para la placa\n");
        return NULL;
    }
    
    // Preparar respuesta
    autos[auto_encontrado].disponible = 0;
    resultado.pos = autos[auto_encontrado].pos;
    resultado.tipo = autos[auto_encontrado].tipo;
    resultado.tarifa = autos[auto_encontrado].tarifa;
    strcpy(resultado.placa, autos[auto_encontrado].placa);
    
    printf("Auto asignado: %s, distancia: %.2f\n", resultado.placa, distancia_min);
    return &resultado;
}

/*
 * Implementación de terminarviaje_1_svc
 */
void *
terminarviaje_1_svc(TerminarViajeArgs *argp, struct svc_req *rqstp)
{
    printf("Terminando viaje del auto %s\n", argp->placa);
    printf("Posición final: (%d, %d), Costo: %.2f\n", 
           argp->pos_final.x, argp->pos_final.y, argp->costo);
    
    // Buscar auto por placa
    int encontrado = 0;
    for(int i = 0; i < N; i++) {
        if(strcmp(autos[i].placa, argp->placa) == 0) {
            autos[i].disponible = 1;  // Marcar como disponible
            autos[i].pos = argp->pos_final; // Actualizar posición
            gananciaTotal += argp->costo;   // Sumar ganancia
            viajesRealizados++;        // Contar viaje
            printf("Auto %s liberado. Nuevas estadísticas: %d viajes, $%.2f ganancia\n",
                   argp->placa, viajesRealizados, gananciaTotal);
            encontrado = 1;
            break;
        }
    }
    
    if (!encontrado) {
        printf("ERROR: No se encontró auto con placa %s\n", argp->placa);
    }
    
    return NULL;
}
/*
 * Implementación de estadoservicio_1_svc
 */
InfoServicio *
estadoservicio_1_svc(void *argp, struct svc_req *rqstp)
{
    static InfoServicio estado;
    int autos_libres = 0;
    
    // Contar autos libres
    for(int i = 0; i < N; i++) {
        if(autos[i].disponible) autos_libres++;
    }
    
    estado.viajesRealizados = viajesRealizados;
    estado.autosLibres = autos_libres;
    estado.ganancia = gananciaTotal;
    
    printf("Estado consultado: %d viajes, %d autos libres, $%.2f ganancia\n",
           viajesRealizados, autos_libres, gananciaTotal);
    
    return &estado;
}

// CONSTRUCTOR - se ejecuta automáticamente al cargar el programa
static void __attribute__((constructor)) initialize_uber_server(void) {
    inicializar_autos();
    printf("Servidor Uber iniciado con %d autos\n", N);
}

// Función para liberar memoria de resultados XDR
bool_t
messageprog_1_freeresult(SVCXPRT *transp, xdrproc_t xdr_result, caddr_t result)
{
    (void) transp;
    
    // Liberar memoria de strings en InfoAuto
    if (xdr_result == (xdrproc_t) xdr_InfoAuto) {
        InfoAuto *info = (InfoAuto *) result;
        if (info->placa != NULL) {
            free(info->placa);
            info->placa = NULL;
        }
    }
    
    xdr_free(xdr_result, result);
    return TRUE;
}