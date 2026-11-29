#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

static void limpiarBufferRestante(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descartar exceso de entrada */
    }
}

static void aMinusculas(const char *origen, char *destino) {
    size_t i = 0;
    while (origen[i] != '\0') {
        destino[i] = (char)tolower((unsigned char)origen[i]);
        i++;
    }
    destino[i] = '\0';
}

static void imprimirDetalle(const Libro *libro) {
    printf("\n------------------------------\n");
    printf("ID:     %d\n", libro->id);
    printf("Titulo: %s\n", libro->titulo);
    printf("Autor:  %s\n", libro->autor);
    printf("Anio:   %d\n", libro->anio);
    printf("Estado: %s\n", libro->estado == 0 ? "Disponible" : "Prestado");
    printf("------------------------------\n");
}

int validarEnteroRango(int minVal, int maxVal) {
    char buffer[100];
    char extra;
    long valor;

    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return minVal;
        }

        if (sscanf(buffer, " %ld %c", &valor, &extra) != 1) {
            printf("Error: el valor ingresado es incorrecto. Intente de nuevo: ");
            continue;
        }

        if (valor < minVal || valor > maxVal) {
            printf("Error: el valor debe estar entre %d y %d: ", minVal, maxVal);
            continue;
        }

        return (int)valor;
    }
}

void leerCadena(char *destino, int tamMax) {
    char buffer[512];

    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
            len--;
        } else {
            limpiarBufferRestante();
        }

        if (len == 0) {
            printf("Error: el texto no puede estar vacio. Intente de nuevo: ");
            continue;
        }

        if ((int)len > tamMax) {
            printf("Error: supera el maximo de %d caracteres. Intente de nuevo: ", tamMax);
            continue;
        }

        strcpy(destino, buffer);
        return;
    }
}

int buscarIndicePorID(const Libro libros[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].id == id) {
            return i;
        }
    }
    return -1;
}

void registrarLibro(Libro libros[], int *cantidad, int n) {
    int disponibles = MAX_LIBROS - *cantidad;
    if (disponibles <= 0) {
        printf("No se pueden agregar mas libros (limite de %d alcanzado).\n", MAX_LIBROS);
        return;
    }

    if (n > disponibles) {
        printf("Solo hay espacio para %d libro(s) mas. Se registraran %d.\n", disponibles, disponibles);
        n = disponibles;
    }

    printf("Ingrese el/los libros:\n");
    for (int k = 0; k < n; k++) {
        Libro nuevo;
        int idTemp;

        printf("\nLibro %d:\n", *cantidad + 1);
        while (1) {
            printf("ID unico (1 - 999999): ");
            idTemp = validarEnteroRango(1, 999999);
            if (buscarIndicePorID(libros, *cantidad, idTemp) != -1) {
                printf("Error: ya existe un libro con el ID %d.\n", idTemp);
            } else {
                nuevo.id = idTemp;
                break;
            }
        }

        printf("Titulo: ");
        leerCadena(nuevo.titulo, MAX_TITULO);

        printf("Autor: ");
        leerCadena(nuevo.autor, MAX_AUTOR);

        printf("Anio (1990 - 2026): ");
        nuevo.anio = validarEnteroRango(1990, 2026);

        nuevo.estado = 0; // Disponible por defecto

        libros[*cantidad] = nuevo;
        (*cantidad)++;
    }
}

void mostrarLibros(const Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    printf("\n%-6s | %-35s | %-22s | %-4s | %-10s\n",
           "ID", "Titulo", "Autor", "Anio", "Estado");
    printf("-------+-------------------------------------+------------------------+------+-----------\n");

    for (int i = 0; i < cantidad; i++) {
        char tituloCorto[36];
        char autorCorto[23];

        strncpy(tituloCorto, libros[i].titulo, 35);
        tituloCorto[35] = '\0';

        strncpy(autorCorto, libros[i].autor, 22);
        autorCorto[22] = '\0';

        printf("%-6d | %-35s | %-22s | %-4d | %-10s\n",
               libros[i].id,
               tituloCorto,
               autorCorto,
               libros[i].anio,
               libros[i].estado == 0 ? "Disponible" : "Prestado");
    }
}

void buscarLibro(const Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados para buscar.\n");
        return;
    }

    printf("\nBuscar por: 1. ID / 2. Titulo\n>> ");
    int criterio = validarEnteroRango(1, 2);

    if (criterio == 1) {
        printf("Ingrese el ID del libro: ");
        int idBuscado = validarEnteroRango(1, 999999);
        int idx = buscarIndicePorID(libros, cantidad, idBuscado);
        if (idx != -1) {
            imprimirDetalle(&libros[idx]);
        } else {
            printf("No se encontro un libro con ID %d.\n", idBuscado);
        }
    } else {
        char consulta[MAX_TITULO + 1];
        char consultaMin[MAX_TITULO + 1];
        int encontrados = 0;

        printf("Ingrese el titulo o parte del titulo: ");
        leerCadena(consulta, MAX_TITULO);
        aMinusculas(consulta, consultaMin);

        for (int i = 0; i < cantidad; i++) {
            char tituloMin[MAX_TITULO + 1];
            aMinusculas(libros[i].titulo, tituloMin);
            if (strstr(tituloMin, consultaMin) != NULL) {
                imprimirDetalle(&libros[i]);
                encontrados++;
            }
        }

        if (encontrados == 0) {
            printf("No se encontraron coincidencias para \"%s\".\n", consulta);
        }
    }
}

void actualizarEstadoLibro(Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    printf("\nIngrese el ID del libro a prestar/devolver: ");
    int idBuscado = validarEnteroRango(1, 999999);
    int idx = buscarIndicePorID(libros, cantidad, idBuscado);

    if (idx == -1) {
        printf("No se encontro un libro con ID %d.\n", idBuscado);
        return;
    }

    libros[idx].estado = (libros[idx].estado == 0) ? 1 : 0;
    printf("Estado actualizado de \"%s\" (ID %d): %s\n",
           libros[idx].titulo,
           libros[idx].id,
           libros[idx].estado == 0 ? "Disponible" : "Prestado");
}

void eliminarLibro(Libro libros[], int *cantidad) {
    if (*cantidad == 0) {
        printf("\nNo hay libros registrados para eliminar.\n");
        return;
    }

    printf("\nIngrese el ID del libro a eliminar: ");
    int idBuscado = validarEnteroRango(1, 999999);
    int idx = buscarIndicePorID(libros, *cantidad, idBuscado);

    if (idx == -1) {
        printf("No se encontro un libro con ID %d.\n", idBuscado);
        return;
    }

    printf("Eliminando \"%s\" (ID %d)...\n", libros[idx].titulo, libros[idx].id);
    for (int i = idx; i < (*cantidad) - 1; i++) {
        libros[i] = libros[i + 1];
    }
    (*cantidad)--;
    printf("Libro eliminado.\n");
}