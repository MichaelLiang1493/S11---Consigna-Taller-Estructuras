#include <stdio.h>
#include <string.h>

#define MAX_LIBROS 10

struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[15];
};

void registrarLibro(struct Libro libros[], int *contador);
void mostrarLibros(struct Libro libros[], int contador);
void buscarLibro(struct Libro libros[], int contador);
void actualizarEstado(struct Libro libros[], int contador);
void eliminarLibro(struct Libro libros[], int *contador);

int main() {
    struct Libro libros[MAX_LIBROS];
    int contador = 0;
    int opcion;

    do {
        printf("\n--- MENU BIBLIOTECA ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1: registrarLibro(libros, &contador); break;
            case 2: mostrarLibros(libros, contador); break;
            case 3: buscarLibro(libros, contador); break;
            case 4: actualizarEstado(libros, contador); break;
            case 5: eliminarLibro(libros, &contador); break;
            case 6: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida\n");
        }
    } while(opcion != 6);

    return 0;
}

void registrarLibro(struct Libro libros[], int *contador) {
    if (*contador >= MAX_LIBROS) {
        printf("No se pueden registrar mas libros.\n");
        return;
    }

    int id;
    printf("ID: ");
    scanf("%d", &id);

    for (int i = 0; i < *contador; i++) {
        if (libros[i].id == id) {
            printf("ID duplicado.\n");
            return;
        }
    }

    libros[*contador].id = id;
    printf("Titulo: ");
    scanf(" %[^\n]", libros[*contador].titulo);
    printf("Autor: ");
    scanf(" %[^\n]", libros[*contador].autor);
    printf("Anio: ");
    scanf("%d", &libros[*contador].anio);
    strcpy(libros[*contador].estado, "Disponible");

    (*contador)++;
    printf("Libro registrado correctamente.\n");
}

void mostrarLibros(struct Libro libros[], int contador) {
    for (int i = 0; i < contador; i++) {
        printf("\nID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
            libros[i].id, libros[i].titulo, libros[i].autor,
            libros[i].anio, libros[i].estado);
    }
}

void buscarLibro(struct Libro libros[], int contador) {
    int id;
    printf("Ingrese ID a buscar: ");
    scanf("%d", &id);

    for (int i = 0; i < contador; i++) {
        if (libros[i].id == id) {
            printf("Libro encontrado: %s - %s\n",
                   libros[i].titulo, libros[i].estado);
            return;
        }
    }
    printf("Libro no encontrado.\n");
}

void actualizarEstado(struct Libro libros[], int contador) {
    int id;
    printf("ID del libro: ");
    scanf("%d", &id);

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

void eliminarLibro(struct Libro libros[], int *contador) {
    int id;
    printf("ID del libro a eliminar: ");
    scanf("%d", &id);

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