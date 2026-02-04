#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

// Estructura del Jugador
struct Jugador {
    char nombreDelJUgador[60];
    int edadDelJugador;
    char rolDelJugador[60];
};

// --- PROTOTIPOS DE FUNCIONES ---
void registroPrincipalDelJugador(struct Jugador *j);
void mostrarEstadoDelNucleo(int nucleo[2][2][2]); // Paso de Arreglo Tridimensional y Paso por Valor
int procesarRespuesta(int respuestaUsuario, int respuestaCorrecta, int *llaves, int *vidas); // Paso por Referencia (*llaves, *vidas)
void limpiarBuffer();

// --- FUNCIÓN DE REGISTRO ---
void registroPrincipalDelJugador(struct Jugador *j){
    int opcionRol;

    printf("====== REGISTRO DEL AVENTURERO ======\n");

    printf("Introduce tu nombre: ");
    scanf(" %[^\n]", j->nombreDelJUgador); // Espacio antes de % para limpiar buffer
    limpiarBuffer();

    printf("Introduce tu edad: ");
    scanf("%d", &j->edadDelJugador);
    limpiarBuffer();

    printf("\nSelecciona tu rol en el circuito:\n");
    printf("1. Mago de circuitos\n");
    printf("2. Espadachin de la resistencia\n");
    printf("3. Arquero del voltaje\n");
    printf("Opcion: ");
    scanf("%d", &opcionRol);
    limpiarBuffer();

    switch(opcionRol) {
        case 1:
            printf("El rol que has elegido es: Mago de circuitos\n");
            strcpy(j->rolDelJugador, "Mago de circuitos");
            break;
        case 2:
            printf("El rol que has elegido es: Espadachin de la resistencia\n");
            strcpy(j->rolDelJugador, "Espadachin de la resistencia");
            break;
        case 3:
            printf("El rol que has elegido es: Arquero del voltaje\n");  
            strcpy(j->rolDelJugador, "Arquero del voltaje");
            break;
        default:
            strcpy(j->rolDelJugador, "Novato del Cableado");
            break;
    }
}

// Función auxiliar para limpiar el buffer de entrada
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Función para mostrar el Arreglo Tridimensional (Visualización del sistema)
// Recibe un arreglo 3D por VALOR (aunque los arrays decaen a punteros, conceptualmente visualizamos el estado)
void mostrarEstadoDelNucleo(int nucleo[2][2][2]) {
    printf("\n--- ESTADO DEL NUCLEO DE ENERGIA (Matriz 3D) ---\n");
    // Capa, Fila, Columna
    for (int k = 0; k < 2; k++) {
        printf("Capa %d:\n", k + 1);
        for (int i = 0; i < 2; i++) {
            printf("[ ");
            for (int j = 0; j < 2; j++) {
                // Si es 1, está encendido, si es 0 está apagado
                printf("%s ", nucleo[k][i][j] == 1 ? "ON" : "OFF");
            }
            printf("]\n");
        }
    }
    printf("------------------------------------------------\n");
}

// Función Lógica Principal: Usa Paso por REFERENCIA para modificar vidas y llaves
int procesarRespuesta(int respuestaUsuario, int respuestaCorrecta, int *llaves, int *vidas) {
    if (respuestaUsuario == respuestaCorrecta) {
        printf("\n>> CORRECTO! Has obtenido una llave.\n");
        (*llaves)++; // Modifica la variable original
        return 1; // Retorna 1 para indicar éxito (usado para la matriz 3D)
    } else {
        printf("\n>> INCORRECTO. El sistema se desestabiliza.\n");
        (*vidas)--; // Modifica la variable original
        return 0; // Retorna 0 para indicar fallo
    }
}

int main() {
    system("chcp 65001"); // Configurar consola para UTF-8 en Windows
    struct Jugador usuario;
    int opcionReiniciar = 0;

    // Logo ASCII
    printf("-------------------------------------------------------------------------\n");
    printf(" .---. .      .---. .---. .---. .---. .---.      .---. .---. .---. .---. \n");
    printf(" |   | |      |   | |       |   |   | |   |  -   | | | |   |     /  |      \n");
    printf(" |---  |      |---  |       |   |---' |   |      | | | |---|    /   |---  \n");
    printf(" |   | |      |   | |       |   |   \\  |   |      |   | |   |  /     |      \n");
    printf(" '---' '---' '---' '---'    '   '    ' '---'      '   ' '   ' '---' '---' \n");
    printf("-------------------------------------------------------------------------\n");

    registroPrincipalDelJugador(&usuario);

    printf("\n-------------------------------------------\n");
    printf("Bienvenido, %s (%s). Prepárate.\n", usuario.nombreDelJUgador, usuario.rolDelJugador);
    printf("Objetivo: Consigue 10 LLAVES respondiendo correctamente.\n");
    printf("Peligro: Si fallas 5 veces, PIERDES.\n");
    printf("-------------------------------------------\n");

    // BUCLE DE REINICIO DEL JUEGO
    do {
        // --- VARIABLES DEL JUEGO ---
        int llaves = 0;
        int vidas = 5;
        int respuesta = 0;
        int victoria = 0;

        // 1. ARREGLO UNIDIMENSIONAL: Respuestas correctas
        int respuestasCorrectas[10] = {1, 2, 1, 3, 2, 1, 3, 2, 1, 2};

        // 2. ARREGLO BIDIMENSIONAL: Preguntas (Matriz de texto)
        // [10 preguntas] [Cadena de caracteres]
        char preguntas[10][250] = {
            "1. ¿Cual es la unidad de resistencia electrica?\n   1) Ohm\n   2) Voltio\n   3) Amperio",
            "2. ¿Que ley establece que V = I * R?\n   1) Ley de Watt\n   2) Ley de Ohm\n   3) Ley de Kirchhoff",
            "3. ¿Que componente almacena energia en un campo electrico?\n   1) Capacitor\n   2) Resistencia\n   3) Inductor",
            "4. ¿Cual es la frecuencia estandar de la corriente alterna en Ecuador?\n   1) 50Hz\n   2) 100Hz\n   3) 60Hz",
            "5. ¿Que instrumento se usa para medir la corriente?\n   1) Voltimetro\n   2) Amperimetro\n   3) Ohmetro",
            "6. En un circuito en serie, ¿que magnitud permanece constante?\n   1) La Corriente\n   2) El Voltaje\n   3) La Potencia",
            "7. ¿Cual es el simbolo quimico de un material conductor como el Cobre?\n   1) Co\n   2) Au\n   3) Cu",
            "8. ¿Que hace un diodo?\n   1) Amplifica la señal\n   2) Permite el paso de corriente en un solo sentido\n   3) Genera luz siempre",
            "9. ¿Cual es la formula de la Potencia Electrica?\n   1) P = V * I\n   2) P = V / R\n   3) P = I * R",
            "10. ¿Que significa LED?\n   1) Low Energy Diode\n   2) Light Emitting Diode\n   3) Large Electronic Device"
        };

        // 3. ARREGLO TRIDIMENSIONAL: Representación visual del Núcleo del Juego
        // [2 Capas] [2 Filas] [2 Columnas] - Se irán encendiendo (1) conforme ganes
        int nucleoEnergia[2][2][2] = {
            { {0, 0}, {0, 0} }, 
            { {0, 0}, {0, 0} }
        };

        printf("\n>>> INICIANDO SISTEMA DE PRUEBAS <<<\n");
        getchar(); // Pausa

        // BUCLE DE PREGUNTAS (10 iteraciones)
        for (int i = 0; i < 10; i++) {
            
            // Condicional de derrota inmediata
            if (vidas <= 0) {
                break; 
            }

            printf("\n\nPREGUNTA #%d (Llaves: %d | Vidas: %d)\n", i + 1, llaves, vidas);
            printf("%s\n", preguntas[i]); // Acceso a Matriz 2D
            printf("Tu respuesta: ");
            scanf("%d", &respuesta);
            limpiarBuffer();

            // Llamada a función con Paso por Referencia (&llaves, &vidas)
            int exito = procesarRespuesta(respuesta, respuestasCorrectas[i], &llaves, &vidas);

            // Manipulación del Arreglo Tridimensional basado en el progreso
            if (exito) {
                // Lógica para llenar la matriz 3D secuencialmente
                int capa = (i / 4) % 2; 
                int fila = (i / 2) % 2;
                int col = i % 2;
                nucleoEnergia[capa][fila][col] = 1; // Encendemos una parte del núcleo
            }

            // Mostrar el estado gráfico usando el arreglo 3D
            mostrarEstadoDelNucleo(nucleoEnergia);
        }

        // --- CONDICIONALES DE FINAL DE JUEGO ---
        if (llaves >= 7) {
            printf("\n***********************************************\n");
            printf(" ¡FELICIDADES %s! HAS GANADO EL JUEGO.\n", usuario.nombreDelJUgador);
            printf(" Has reparado el núcleo de energía al 100%%.\n");
            printf("***********************************************\n");
            victoria = 1;
        } else {
            printf("\nXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
            printf(" GAME OVER. Te has quedado sin vidas o sin llaves.\n");
            printf(" Llaves conseguidas: %d/7\n", llaves);
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
        }

        // Preguntar si quiere reiniciar
        printf("\n¿Deseas volver a intentar salvar el circuito? (1 = Si, 0 = No): ");
        scanf("%d", &opcionReiniciar);
        limpiarBuffer();

        if (opcionReiniciar == 1) {
            printf("\nReinicando sistemas...\n\n");
        }

    } while (opcionReiniciar == 1);

    printf("\nGracias por jugar. Programa finalizado.\n");

    return 0;
}