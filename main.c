#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTOS 100

/* Estructuras */

struct Producto {
    int id;
    char nombre[50];
    int cantidad;
    float precio;
};

struct Inventario {
    struct Producto listaProductos[MAX_PRODUCTOS];
    int total;
};


/* Funciones que hace el menu*/


void menu();
void inicializarInventario(struct Inventario *puntero);
void agregarProducto(struct Inventario *puntero);
void eliminarProducto(struct Inventario *puntero);
void listarProductos(struct Inventario *puntero);
void buscarProducto(struct Inventario *puntero);
void actualizarStock(struct Inventario *puntero);


/*Funcion principal*/

int main(void) {
    struct Inventario inventario;
    int opcion;

    inicializarInventario(&inventario);

    /*Bucle del menu*/
    do {
        menu();
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                agregarProducto(&inventario);
                break;
            case 2:
                buscarProducto(&inventario);
                break;
            case 3:
                eliminarProducto(&inventario);
                break;
            case 4:
                listarProductos(&inventario);
                break;
            case 5:
                actualizarStock(&inventario);
                break;
            case 6:
                printf("\nSaliendo del sistema...\n");
                break;
            default:
                printf("\nOpcion no valida.\n");
        }

    } while (opcion != 6);

    return 0;
}


/*Funciones varias*/

void inicializarInventario(struct Inventario *puntero) {

    puntero->total = 0;
}

/* Menu */

void menu() {
    printf("\n---------------------------------\n");
    printf(" SISTEMA DE GESTION INVENTARIO\n");
    printf("-----------------------------------\n");
    printf("1. Agregar producto\n");
    printf("2. Buscar producto\n");
    printf("3. Eliminar producto\n");
    printf("4. Listar productos\n");
    printf("5. Actualizar stock\n");
    printf("6. Salir\n");
    printf("----------------------------------\n");
};

/*funciones con productos*/

void agregarProducto(struct Inventario *puntero){

    char texto[25];

    char *nombreTemporal = malloc(50 * sizeof(char));

    if (puntero->total >= MAX_PRODUCTOS){
        printf("\nInventario lleno\n");
        free(nombreTemporal);
        return;
    }
    printf("\nIngrese ID: ");
    scanf("%d", &puntero->listaProductos[puntero->total].id);

    printf("Ingrese nombre (Sin espacios): ");
    scanf("%s", nombreTemporal);

    strcpy(puntero->listaProductos[puntero->total].nombre, nombreTemporal);

    printf("Ingrese cantidad: ");
    scanf("%d", &puntero->listaProductos[puntero->total].cantidad);

    printf("Ingrese precio (EUR): ");
    scanf("%s", texto);
    puntero->listaProductos[puntero->total].precio = atof(texto);

    puntero->total++;

    free(nombreTemporal);

    printf("Producto agregado.");
}


void listarProductos(struct Inventario *puntero) {

    int i;

    if (puntero->total == 0) {

        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\n---------- INVENTARIO ----------\n");

    for (i = 0; i < puntero->total; i++) {

        printf("\nProducto %d\n", i + 1);
        printf("ID: %d\n", puntero->listaProductos[i].id);
        printf("Nombre: %s\n", puntero->listaProductos[i].nombre);
        printf("Cantidad: %d\n", puntero->listaProductos[i].cantidad);
        printf("Precio: %.2f\n", puntero->listaProductos[i].precio);
    }
}


void buscarProducto(struct Inventario *puntero) {

    int id;
    int i;
    bool encontrado = false;

    if (puntero->total == 0) {

        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\nIngrese ID a buscar: ");
    scanf("%d", &id);

    for (i = 0; i < puntero->total; i++) {

        if (puntero->listaProductos[i].id == id) {

            printf("\nProducto encontrado:\n");
            printf("ID: %d\n", puntero->listaProductos[i].id);
            printf("Nombre: %s\n", puntero->listaProductos[i].nombre);
            printf("Cantidad: %d\n", puntero->listaProductos[i].cantidad);
            printf("Precio: %.2f\n", puntero->listaProductos[i].precio);

            encontrado = true;
            break;
        }
    }

    if (encontrado == false) {

        printf("\nProducto no encontrado.\n");
    }
}


void eliminarProducto(struct Inventario *puntero) {

    int id;
    int i;
    int j;
    bool encontrado = false;

    if (puntero->total == 0) {

        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\nIngrese ID a eliminar: ");
    scanf("%d", &id);

    for (i = 0; i < puntero->total; i++) {

        if (puntero->listaProductos[i].id == id) {

            for (j = i; j < puntero->total - 1; j++) {

                puntero->listaProductos[j] = puntero->listaProductos[j + 1];
            }

            puntero->total--;
            encontrado = true;

            printf("\nProducto eliminado correctamente.\n");
            break;
        }
    }

    if (!encontrado) {
        printf("\nProducto no encontrado.\n");
    }
}

void actualizarStock(struct Inventario *puntero) {

    int id;
    int i;
    int nuevaCantidad;
    bool encontrado = false;

    if (puntero->total == 0) {

        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\nIngrese ID del producto: ");
    scanf("%d", &id);

    for (i = 0; i < puntero->total; i++) {

        if (puntero->listaProductos[i].id == id) {

            printf("Nueva cantidad: ");
            scanf("%d", &nuevaCantidad);

            puntero->listaProductos[i].cantidad = nuevaCantidad;

            printf("\nStock actualizado correctamente.\n");

            encontrado = true;
            break;
        }
    }

    if (!encontrado) {

        printf("\nProducto no encontrado.\n");
    }
}
