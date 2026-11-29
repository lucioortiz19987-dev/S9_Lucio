#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_LIBROS 10
#define MAX_TITULO 100
#define MAX_AUTOR 50
#define MAX_ESTADO 15

typedef struct {
    int id;
    char titulo[MAX_TITULO + 1];
    char autor[MAX_AUTOR + 1];
    int anio;
    int estado; // 0 = Disponible, 1 = Prestado
} Libro;

int validarEnteroRango(int minVal, int maxVal);
void leerCadena(char *destino, int tamMax);
int buscarIndicePorID(const Libro libros[], int cantidad, int id);
void registrarLibro(Libro libros[], int *cantidad, int n);
void mostrarLibros(const Libro libros[], int cantidad);
void buscarLibro(const Libro libros[], int cantidad);
void actualizarEstadoLibro(Libro libros[], int cantidad);
void eliminarLibro(Libro libros[], int *cantidad);

#endif
