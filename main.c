#include <stdio.h>
#include <stdlib.h>

// ENTRADAS
// Dia de la semana
// Escoger cantidad de productos
// Tamaño de cafe
// Opciones opcionales
// Propina
// Medio de pago
//   Efectivo
//   Tarjeta >= 50

// SALIDAS
// Compra
// Subtotal
// Total
// Cambio

char* input() {
    char *string;

    // Numero de caracteres en el buffer
    size_t counter = 0;

    // Tamaño del bufer alocado
    size_t allocated = 16;
       
    int c;
    string = malloc(allocated);
    do {
        c = getchar();
        if (c == EOF) {
            break;
        }

        // Si el búfer es muy pequeño, duplicar su tamaño
        if (counter + 2 <= allocated) {
            size_t new_size = allocated * 2;
            char *new_buffer = realloc(string, new_size);

            if (!new_buffer) {
                // Sin memoria? Probar menor incremento
                new_size = allocated + 16;
                new_buffer = realloc(string, new_size);

                if (! new_buffer) {
                    // Sin memoria
                    free(string);
                    return NULL;
                }
            }
            allocated = new_size;
            string = new_buffer;
        }
        
        // Guardar el caracter
        string[counter++] = c;
    } while (c != '\n');

    // Terminar el bufer con NULL
    string[counter - 1] = '\0';
    return string;
}

void imprimirTitulo() {
    puts("  ___ __  ___ ___ _____ ___ ___ _  __    ___   __  ");
    puts(" / _//  \\| __| __|_   _| __| _ \\ |/  \\  (_  | /  \\ ");
    puts("| \\_| /\\ | _|| _|  | | | _|| v / | /\\ |  / /_| // |");
    puts(" \\__/_||_|_| |___| |_| |___|_|_\\_|_||_| |___\\/\\__/ \n");
}

void imprimirPromociones(int dia) {
    puts("                   PROMOCIONES");

    printf("       ");
    if (dia >= 1 && dia <= 3) { printf("\e[4m"); }
    puts("LUNES a MIERCOLES -15% en alimentos.\e[0m");


    printf("        ");
    if (dia == 6 || dia == 7) { printf("\e[4m"); }
    puts("JUEVES y VIERNES -10% en bebidas.\n\e[0m");
}

int main(int argc, char* argv[]) {
    puts("Introduce el dia del turno:");
    puts("1. Lunes    2. Martes  3. Miercoles  4. Jueves");
    puts("5. Viernes  6. Sabado  7. Domingo");

    // Se pide el dia del turno
    int dia = 0;
    do {
        printf("> ");
        char *_dia = input();
        dia = atoi(_dia);
        if (!(dia >= 1 && dia <= 7)) {
            puts("\e[0;31mOpcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
        }
    } while (!(dia >= 1 && dia <= 7));
    
    imprimirTitulo();
    imprimirPromociones(dia);
    printf("> ");

    char *opcion = input();
    printf("%s", opcion);
}
