#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "biblioteca.h"
#include "validaciones.h"

void registrarLibro(Libro *libros, int *contador) {
    if (*contador >= MAX_LIBROS) {
        printf("\nNo se pueden registrar mas de %d libros.\n", MAX_LIBROS);
        return;
    }

    char entrada[100];
    Libro nuevo;

    // ID único
    do {
        printf("Ingrese ID del libro: ");
        fgets(entrada, sizeof(entrada), stdin);
        entrada[strcspn(entrada, "\n")] = '\0';
        
        if (!esEnteroPositivo(entrada)) {
        printf("Informacion no valida, vuelva a ingresar de nuevo.\n");
        }
    } while (!esEnteroPositivo(entrada));

    nuevo.id = atoi(entrada);

    // Verificar duplicado
    for (int i = 0; i < *contador; i++) {
        if (libros[i].id == nuevo.id) {
            printf("ID ya existente. Registro cancelado.\n");
            return;
        }
    }

    // Título
    do {
        printf("Ingrese el titulo: ");
        fgets(nuevo.titulo, sizeof(nuevo.titulo), stdin);
        nuevo.titulo[strcspn(nuevo.titulo, "\n")] = '\0';
    } while (strlen(nuevo.titulo) == 0);

    // Autor
    do {
        printf("Ingrese el autor: ");
        fgets(nuevo.autor, sizeof(nuevo.autor), stdin);
        nuevo.autor[strcspn(nuevo.autor, "\n")] = '\0';

        if (!esSoloLetras(nuevo.autor)) {
        printf("Informacion no valida, vuelva a ingresar de nuevo.\n");
        }
    } while (!esSoloLetras(nuevo.autor));

    // Año
    do {
        printf("Ingrese el año de publicacion: ");
        fgets(entrada, sizeof(entrada), stdin);
        entrada[strcspn(entrada, "\n")] = '\0';

        if (!esEnteroPositivo(entrada)) {
        printf("Informacion no valida, vuelva a ingresar de nuevo.\n");
        }
    } while (!esEnteroPositivo(entrada));

    nuevo.anio = atoi(entrada);

    strcpy(nuevo.estado, "Disponible");

    libros[*contador] = nuevo;
    (*contador)++;
    printf("\nLibro registrado con exito.\n");
}

void mostrarLibros(Libro *libros, int contador) {
    printf("\n%-5s %-30s %-20s %-6s %-12s\n", "ID", "Titulo", "Autor", "Año", "Estado");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < contador; i++) {
        printf("%-5d %-30s %-20s %-6d %-12s\n",
               libros[i].id, libros[i].titulo, libros[i].autor, libros[i].anio, libros[i].estado);
    }
}

void buscarLibro(Libro *libros, int contador) {
    char entrada[100];
    printf("Buscar por ID o titulo: ");
    fgets(entrada, sizeof(entrada), stdin);
    entrada[strcspn(entrada, "\n")] = '\0';

    for (int i = 0; i < contador; i++) {
        if (libros[i].id == atoi(entrada) || strcasecmp(libros[i].titulo, entrada) == 0) {
            printf("\n📖 Libro encontrado:\n");
            printf("ID: %d\nTitulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n",
                   libros[i].id, libros[i].titulo, libros[i].autor, libros[i].anio, libros[i].estado);
            return;
        }
    }
    printf("Libro no encontrado.\n");
}

void actualizarEstado(Libro *libros, int contador) {
    char entrada[100];
    printf("Ingrese ID del libro a actualizar: ");
    fgets(entrada, sizeof(entrada), stdin);
    entrada[strcspn(entrada, "\n")] = '\0';

    int id = atoi(entrada);
    for (int i = 0; i < contador; i++) {
        if (libros[i].id == id) {
            if (strcmp(libros[i].estado, "Disponible") == 0)
                strcpy(libros[i].estado, "Prestado");
            else
                strcpy(libros[i].estado, "Disponible");
            printf("Estado actualizado.\n");
            return;
        }
    }
    printf("Libro no encontrado.\n");
}

void eliminarLibro(Libro *libros, int *contador) {
    char entrada[100];
    printf("Ingrese ID del libro a eliminar: ");
    fgets(entrada, sizeof(entrada), stdin);
    entrada[strcspn(entrada, "\n")] = '\0';

    int id = atoi(entrada);
    for (int i = 0; i < *contador; i++) {
        if (libros[i].id == id) {
            for (int j = i; j < *contador - 1; j++) {
                libros[j] = libros[j + 1];
            }
            (*contador)--;
            printf("Libro eliminado.\n");
            return;
        }
    }
    printf("Libro no encontrado.\n");
}