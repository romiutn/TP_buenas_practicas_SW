#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct datosAlmacenados {
    int Direccion;
    int Medicion;
    char UnidaddeMedida[100];
};

void convertirMayusculas(char *cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        cadena[i] = (char)toupper((unsigned char)cadena[i]);
    }
}

int ingresarNodo(struct datosAlmacenados *nodo) {
    char unidad[100];

    do {
        printf("Direccion (1 a 124): ");
        if (scanf("%d", &nodo->Direccion) != 1)
            return 0;
    } while (nodo->Direccion < 1 || nodo->Direccion > 124);

    printf("Medicion: ");
    if (scanf("%d", &nodo->Medicion) != 1)
        return 0;

    printf("Unidad de medida: ");
    if (scanf("%99s", unidad) != 1)
        return 0;

    convertirMayusculas(unidad);
    strcpy(nodo->UnidaddeMedida, unidad);

    return 1;
}

void imprimirNodos(const struct datosAlmacenados *p, int nodos) {
    char unidad[100];
    int encontrados = 0;

    if (nodos == 0) {
        printf("No hay nodos almacenados.\n");
        return;
    }

    printf("Ingrese la unidad de medida a buscar: ");
    if (scanf("%99s", unidad) != 1)
        return;

    convertirMayusculas(unidad);

    for (int i = 0; i < nodos; i++) {
        if (strcmp(p[i].UnidaddeMedida, unidad) == 0) {
            printf("\nDireccion: %d\n", p[i].Direccion);
            printf("Medicion: %d\n", p[i].Medicion);
            printf("Unidad de medida: %s\n", p[i].UnidaddeMedida);
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("No se encontraron nodos.\n");
}

int main() {
    struct datosAlmacenados *p = NULL;
    int nodos = 0;
    int opcion = 0;
    int cantidad;

    do {
        printf("\n1- Ingresar nodos iniciales\n");
        printf("2- Agregar nuevos nodos\n");
        printf("3- Buscar nodos por unidad de medida\n");
        printf("4- Salir\n");
        printf("Ingrese una opcion: ");

        if (scanf("%d", &opcion) != 1)
            break;

        switch (opcion) {
        case 1:
        case 2: {
            if (opcion == 1 && nodos > 0) {
                printf("Ya existen nodos. Utilice la opcion 2.\n");
                break;
            }

            printf("Cantidad de nodos a ingresar: ");
            if (scanf("%d", &cantidad) != 1) {
                free(p);
                return 1;
            }

            if (cantidad < 1 || cantidad > 124 - nodos) {
                printf("Cantidad incorrecta. Maximo total: 124.\n");
                break;
            }

            struct datosAlmacenados *aux;

            aux = (struct datosAlmacenados *)realloc(
                p, (nodos + cantidad) * sizeof(struct datosAlmacenados));

            if (aux == NULL) {
                printf("Error al reservar memoria.\n");
                break;
            }

            p = aux;

            for (int i = nodos; i < nodos + cantidad; i++) {
                printf("\nNodo %d\n", i + 1);

                if (!ingresarNodo(&p[i])) {
                    free(p);
                    return 1;
                }
            }

            nodos += cantidad;
            printf("Total de nodos: %d\n", nodos);
            break;
        }

        case 3:
            imprimirNodos(p, nodos);
            break;

        case 4:
            printf("Fin del programa.\n");
            break;

        default:
            printf("Opcion incorrecta.\n");
        }

    } while (opcion != 4);

    free(p);
    return 0;
}
