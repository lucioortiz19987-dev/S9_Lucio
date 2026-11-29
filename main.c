#include <stdio.h>
#include "funciones.h"

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    Libro biblioteca[MAX_LIBROS];
    int contL = 0;
    int opc, opc2;

    do {
        printf("\nSeleccione una opcion:\n");
        printf("1.Registrar libro (%d/%d)\n", contL, MAX_LIBROS);
        printf("2.Mostrar libro(s)\n");
        printf("3.Buscar libro\n");
        printf("4.Prestar/Devolver libro\n");
        printf("5.Eliminar libro\n");
        printf(">> ");
        opc = validarEnteroRango(1, 5);

        switch (opc) {
            case 1: {
                if (contL >= MAX_LIBROS) {
                    printf("Ya se alcanzo el maximo de %d libros.\n", MAX_LIBROS);
                    break;
                }
                int maxPosible = MAX_LIBROS - contL;
                printf("Cuantos libros desea ingresar (1 - %d): ", maxPosible);
                int n = validarEnteroRango(1, maxPosible);
                registrarLibro(biblioteca, &contL, n);
                break;
            }
            case 2:
                mostrarLibros(biblioteca, contL);
                break;
            case 3:
                buscarLibro(biblioteca, contL);
                break;
            case 4:
                actualizarEstadoLibro(biblioteca, contL);
                break;
            case 5:
                eliminarLibro(biblioteca, &contL);
                break;
            default:
                break;
        }

        printf("Desea seleccionar otra opcion 1.Si/2.No: ");
        opc2 = validarEnteroRango(1, 2);
    } while (opc2 == 1);

    return 0;
}