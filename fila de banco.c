#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Persona {
	char nombre[50];
	char estado[20];   // preferente o normal
	char tramite[50];  // tipo de trámite
	int id;            
	struct Persona *anterior;
	struct Persona *siguiente;
} Persona;

Persona *inicio = NULL;
Persona *fin = NULL;
int contadorID = 1;

// Crear nueva persona
Persona* crearPersona(char nombre[], char estado[], char tramite[]) {
	Persona *nueva = (Persona*) malloc(sizeof(Persona));
	strcpy(nueva->nombre, nombre);
	strcpy(nueva->estado, estado);
	strcpy(nueva->tramite, tramite);
	nueva->id = contadorID++;
	nueva->anterior = NULL;
	nueva->siguiente = NULL;
	return nueva;
}

// Agregar persona a la fila
void agregarPersona(char nombre[], char estado[], char tramite[]) {
	Persona *nueva = crearPersona(nombre, estado, tramite);
	
	if (inicio == NULL) { 
		inicio = fin = nueva;
	} else if (strcmp(estado, "preferente") == 0) {
		nueva->siguiente = inicio;
		inicio->anterior = nueva;
		inicio = nueva;
	} else {
		fin->siguiente = nueva;
		nueva->anterior = fin;
		fin = nueva;
	}
}

void atenderPersona() {
	if (inicio == NULL) {
		printf("La fila está vacía.\n");
		return;
	}
	
	Persona *atendida = inicio;
	printf("Atendiendo a: %s (ID: %d, %s, tramite: %s)\n",
		   atendida->nombre, atendida->id, atendida->estado, atendida->tramite);
	
	inicio = inicio->siguiente;
	if (inicio != NULL) {
		inicio->anterior = NULL;
	} else {
		fin = NULL; 
	}
	
	free(atendida);
}

// Mostrar fila de inicio a fin
void mostrarFila() {
	Persona *actual = inicio;
	printf("\nFila actual:\n");
	while (actual != NULL) {
		printf("ID:%d | %s | %s | tramite: %s\n",
			   actual->id,
			   actual->nombre,
			   actual->estado,
			   actual->tramite);
		actual = actual->siguiente;
	}
	if (inicio == NULL) printf("Vacía\n");
}

// Filtrar fila por estado o tramite
void filtrarFila() {
	if (inicio == NULL) {
		printf("La fila está vacía.\n");
		return;
	}
	
	int opcion;
	char criterio[50];
	
	printf("\n--- FILTRO ---\n");
	printf("1. Mostrar solo preferentes\n");
	printf("2. Mostrar solo normales\n");
	printf("3. Buscar por tramite\n");
	printf("Opcion: ");
	scanf("%d", &opcion);
	getchar(); 
	
	Persona *actual = inicio;
	int encontrado = 0;
	
	switch(opcion) {
	case 1:
		while (actual != NULL) {
			if (strcmp(actual->estado, "preferente") == 0) {
				printf("ID:%d | %s | %s | tramite: %s\n",
					   actual->id, actual->nombre, actual->estado, actual->tramite);
				encontrado = 1;
			}
			actual = actual->siguiente;
		}
		break;
		
	case 2:
		while (actual != NULL) {
			if (strcmp(actual->estado, "normal") == 0) {
				printf("ID:%d | %s | %s | tramite: %s\n",
					   actual->id, actual->nombre, actual->estado, actual->tramite);
				encontrado = 1;
			}
			actual = actual->siguiente;
		}
		break;
		
	case 3:
		printf("Ingrese tramite a buscar: ");
		fgets(criterio, 50, stdin);
		criterio[strcspn(criterio, "\n")] = 0;
		
		while (actual != NULL) {
			if (strcmp(actual->tramite, criterio) == 0) {
				printf("ID:%d | %s | %s | tramite: %s\n",
					   actual->id, actual->nombre, actual->estado, actual->tramite);
				encontrado = 1;
			}
			actual = actual->siguiente;
		}
		break;
		
	default:
		printf("Opción inválida.\n");
		return;
	}
	
	if (!encontrado) printf("No se encontraron resultados.\n");
}

int main() {
	int opcion;
	char nombre[50], estado[20], tramite[50];
	
	do {
		printf("\n--- MENU BANCO ---\n");
		printf("1. Agregar persona\n");
		printf("2. Atender persona\n");
		printf("3. Mostrar fila\n");
		printf("4. Filtrar fila\n");
		printf("5. Salir\n");
		printf("Opcion: ");
		scanf("%d", &opcion);
		getchar(); 
		
		switch (opcion) {
		case 1:
			printf("Nombre: ");
			fgets(nombre, 50, stdin); nombre[strcspn(nombre, "\n")] = 0;
			
			printf("Estado (normal/preferente): ");
			fgets(estado, 20, stdin); estado[strcspn(estado, "\n")] = 0;
			
			printf("Tramite: ");
			fgets(tramite, 50, stdin); tramite[strcspn(tramite, "\n")] = 0;
			
			agregarPersona(nombre, estado, tramite);
			break;
			
		case 2:
			atenderPersona();
			break;
			
		case 3:
			mostrarFila();
			break;
			
		case 4:
			filtrarFila();
			break;
			
		case 5:
			printf("Saliendo...\n");
			break;
			
		default:
			printf("Opción inválida.\n");
		}
		
	} while (opcion != 5);
	
	return 0;
}
