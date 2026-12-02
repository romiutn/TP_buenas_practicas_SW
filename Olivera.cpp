#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct datosAlmacenados {
    int Direccion;
    int Medicion;
    char UnidaddeMedida[100];
};

// Lee una linea y descarta entradas demasiado largas.
int leerLinea(const char *mensaje, char *texto, int tamanio) {
    int c;
    while (1) {
        printf("%s", mensaje);
        if (fgets(texto, tamanio, stdin) == NULL)
            return 0;
        if (strchr(texto, '\n') != NULL) {
            texto[strcspn(texto, "\n")] = '\0';
            return 1;
        }
        if (feof(stdin))
            return 1;
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Entrada demasiado larga. Intente nuevamente.\n");
    }
}

// Lee un numero entero y vuelve a pedirlo si se ingresa texto.
int leerEntero(const char *mensaje, int *valor) {
    char texto[100];
    char extra;
    while (leerLinea(mensaje, texto, sizeof(texto))) {
        if (sscanf(texto, "%d %c", valor, &extra) == 1)
            return 1;
        printf("Ingrese un numero entero valido.\n");
    }
    return 0;
}

// Convierte las letras minusculas de a-z a mayusculas.
void convertirMayusculas(char *cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (cadena[i] >= 'a' && cadena[i] <= 'z')
            cadena[i] = cadena[i] - 'a' + 'A';
    }
}

// Lee una unidad de medida de hasta 99 caracteres, sin espacios.
int leerUnidad(const char *mensaje, char *unidad) {
    char texto[200];
    char extra;
    while (leerLinea(mensaje, texto, sizeof(texto))) {
        if (sscanf(texto, "%99s %c", unidad, &extra) == 1) {
            convertirMayusculas(unidad);
            return 1;
        }
        printf("Ingrese una unidad de medida valida.\n");
    }
    return 0;
}

// Carga los datos de un nodo mediante un puntero a la estructura.
int ingresarNodo(struct datosAlmacenados *nodo) {
    char unidad[100];
    do {
        if (!leerEntero("Direccion (1 a 124): ", &nodo->Direccion))
            return 0;
        if (nodo->Direccion < 1 || nodo->Direccion > 124)
            printf("Direccion fuera de rango.\n");
    } while (nodo->Direccion < 1 || nodo->Direccion > 124);
    if (!leerEntero("Medicion: ", &nodo->Medicion))
        return 0;
    if (!leerUnidad("Unidad de medida: ", unidad))
        return 0;
    strcpy(nodo->UnidaddeMedida, unidad);
    return 1;
}

// Amplia el arreglo dinamico sin perder los nodos anteriores.
int agregarNodos(struct datosAlmacenados **p, int *nodos) {
    int cantidad;
    if (*nodos == 124) {
        printf("Se alcanzo el maximo de nodos.\n");
        return 1;
    }
    do {
        if (!leerEntero("Cantidad de nodos a ingresar: ", &cantidad))
            return 0;
        if (cantidad < 1 || cantidad > 124 - *nodos)
            printf("Cantidad incorrecta. Maximo disponible: %d.\n", 124 - *nodos);
    } while (cantidad < 1 || cantidad > 124 - *nodos);
    struct datosAlmacenados *aux = (struct datosAlmacenados *)realloc(
        *p, (*nodos + cantidad) * sizeof(struct datosAlmacenados));
    if (aux == NULL) {
        printf("Error al reservar memoria.\n");
        return 1;
    }
    *p = aux;
    for (int i = 0; i < cantidad; i++) {
        printf("\nNodo %d\n", *nodos + 1);
        if (!ingresarNodo(&(*p)[*nodos]))
            return 0;
        (*nodos)++;
    }
    printf("Total de nodos: %d\n", *nodos);
    return 1;
}

// Muestra todos los nodos que coinciden con la unidad solicitada.
void imprimirNodos(const struct datosAlmacenados *p, int nodos) {
    char unidad[100];
    int encontrados = 0;
    if (nodos == 0) {
        printf("No hay nodos almacenados.\n");
        return;
    }
    if (!leerUnidad("Ingrese la unidad de medida a buscar: ", unidad))
        return;
    for (int i = 0; i < nodos; i++) {
        if (strcmp(p[i].UnidaddeMedida, unidad) == 0) {
            printf("\nDireccion: %d\n", p[i].Direccion);
            printf("Medicion: %d\n", p[i].Medicion);
            printf("Unidad de medida: %s\n", p[i].UnidaddeMedida);
            encontrados++;
        }
    }
    printf("Nodos encontrados: %d\n", encontrados);
}

int main() {
    struct datosAlmacenados *p = NULL;
    int nodos = 0;
    int opcion;
    int continuar = 1;
    while (continuar) {
        printf("\n--- RED RS485 ---\n");
        printf("1- Ingresar nodos iniciales\n");
        printf("2- Agregar nuevos nodos\n");
        printf("3- Buscar nodos por unidad de medida\n");
        printf("4- Salir\n");
        if (!leerEntero("Ingrese una opcion: ", &opcion))
            break;
        switch (opcion) {
        case 1:
            if (nodos > 0)
                printf("Ya existen nodos. Utilice la opcion 2.\n");
            else
                continuar = agregarNodos(&p, &nodos);
            break;
        case 2:
            continuar = agregarNodos(&p, &nodos);
            break;
        case 3:
            imprimirNodos(p, nodos);
            break;
        case 4:
            continuar = 0;
            break;
        default:
            printf("Opcion incorrecta.\n");
            break;
        }
    }
    free(p);
    printf("Fin del programa.\n");
    return 0;
}
