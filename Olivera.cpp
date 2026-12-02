 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct datosAlmacenados {
    int Direccion;
    int Medicion;
    char UnidaddeMedida[100];
};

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

                do {
                    printf("Direccion (1 a 124): ");
                    if (scanf("%d", &p[i].Direccion) != 1) {
                        free(p);
                        return 1;
                    }
                } while (p[i].Direccion < 1 || p[i].Direccion > 124);

                printf("Medicion: ");
                if (scanf("%d", &p[i].Medicion) != 1) {
                    free(p);
                    return 1;
                }

                printf("Unidad de medida: ");
                if (scanf("%99s", p[i].UnidaddeMedida) != 1) {
                    free(p);
                    return 1;
                }
            }

            nodos += cantidad;
            printf("Total de nodos: %d\n", nodos);
            break;
        }

        case 3:
            printf("Busqueda pendiente de implementar.\n");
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
