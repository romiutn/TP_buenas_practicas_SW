#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct usuario {
	
	struct datosAlmacenados *p;
	int Direccion;
	int Medicion;
	char UnidaddeMedida[100];
};
	
void imprimirNodos(){
	
	
}
int main(int argc, char *argv[]) {
	
	int opcion=0;
	int nodos;
	
	
	struct datosAlmacenados *p; //arreglo de estructuras
	
	struct usuario persona1;
	
	do{
		printf("\n1-Ingrese cantidad de nodos");
		printf("\n2-Ingrese nueva cantidad de nodos");
		printf("\n3-Imprimir por pantalla");
		printf("\nIngrese una opcion: ");
		scanf("%d",&opcion);
		
		switch(opcion){
		case 1:
		
		printf("\nCantidad de nodos: ");	
		scanf("%d",&nodos);
		if(nodos>0&& nodos<125){
		p=(struct datosAlmacenados*)malloc(sizeof(struct datosAlmacenados));
		
		}
		break;
		
		case 2:
			printf("\nNueva cantidad de nodos: ");	
			scanf("%d",&nodos);
			
			p=(struct datosAlmacenados*)calloc(p,nodos*(sizeof(struct datosAlmacenados)));
			
		break;	
			
		case 3:
			
		break;	
		
		}
		
		}while(opcion !=4);
	
	return 0;
}

