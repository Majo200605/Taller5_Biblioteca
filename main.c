#include <stdio.h>
#include <stdlib.h>
#include "biblioteca.h"

int main() {
    Libro libros[MAX_LIBROS];
    int contador = 0;
    int opcion;
    char entrada[10];

    do {
        printf("\n--- Biblioteca ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        fgets(entrada, sizeof(entrada), stdin);
        opcion = atoi(entrada);

        switch (opcion) {
            case 1: registrarLibro(libros, &contador); break;
            case 2: mostrarLibros(libros, contador); break;
            case 3: buscarLibro(libros, contador); break;
            case 4: actualizarEstado(libros, contador); break;
            case 5: eliminarLibro(libros, &contador); break;
            case 6: printf("Saliendo...\n"); break;
            default: printf("Opcion inválida.\n");
        }
    } while (opcion != 6);

    return 0;
}