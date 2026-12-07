#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* - ANALISIS -
 * ENTRADAS:
 * Dia de la semana
 * Escoger cantidad de productos
 * Tamaño de café
 * Opciones opcionales
 * Propina
 * Medio de pago
 *   Efectivo
 *   Tarjeta >= 50
 * 
 * SALIDAS:
 * Compra
 * Subtotal
 * Total
 * Cambio
 */

typedef struct Ticket {
    int cafe_americano;
    int capuchino;
    int te_chai;
    int frappe;
    int sandwhich;
    int pan_dulce;
    int ensalada;

    float propina;
    float metodo_pago;
    float subtotal;
    float total;
} Ticket;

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

// Titulo, siempre se muestra
void imprimirTitulo() {
    puts("  ___ __  ___ ___ _____ ___ ___ _  __    ___   __  ");
    puts(" / _//  \\| __| __|_   _| __| _ \\ |/  \\  (_  | /  \\ ");
    puts("| \\_| /\\ | _|| _|  | | | _|| v / | /\\ |  / /_| // |");
    puts(" \\__/_||_|_| |___| |_| |___|_|_\\_|_||_| |___\\/\\__/ \n");
}

// Imprime las promociones segun el dia
void imprimirPromociones(int dia) {
    puts("                   PROMOCIONES");

    printf("       ");
    if (dia >= 1 && dia <= 3) {
        printf("\e[4m");
    }
    printf("%s", "LUNES a MIERCOLES -15% en alimentos.\e[0m\n");


    printf("        ");
    if (dia == 4 || dia == 5) {
        printf("\e[4m");
    }
    printf("%s", "JUEVES y VIERNES -10% en bebidas.\n\e[0m\n");
}

void imprimirMenu() {
    printf("%s\n", "                1. Crear ticket");
    printf("%s\n", "                2. Hacer corte");
    printf("%s\n", "                3. Cerrar sesion");
}

void imprimirMenuTicket() {
    printf("%s\n", "  1. Capturar producto");
    printf("%s\n", "  2. Añadir propina");
    printf("%s\n", "  3. Añadir método de pago");
    printf("%s\n", "  4. Cancelar compra");
    printf("%s\n", "  5. Finalizar compra");
}

void limpiarPantalla() {
    printf("\e[2J\e[H");
}

bool productoTieneDescuento(int clave, int dia) {
    return (dia >= 1 && dia <= 3 && clave >= 5 && clave <= 7) || (dia >= 4 && dia <= 5 && clave >= 1 && clave <= 4);
}

float obtenerPrecioProducto(int clave) {
    switch (clave) {
        case 1: return 35.0f;
        case 2: return 48.0f;
        case 3: return 42.0f;
        case 4: return 65.0f;
        case 5: return 70.0f;
        case 6: return 22.0f;
        case 7: return 85.0f;
        default: return 0;
    }
}

float calcularDescuentoProducto(int clave, int cantidad, int dia) {
    if (dia >= 1 && dia <= 3) {
        // Alimentos
        if (clave >= 5 && clave <= 7) {
            return obtenerPrecioProducto(clave) * 0.15f;
        }
    }
    else if (dia == 4 || dia == 5) {
        // Bebidas
        if (clave >= 1 && clave <= 4) {
            return obtenerPrecioProducto(clave) * 0.10f;
        }
    }

    // No tiene descuento
    return 0.0f;
}

float calcularPrecioProductos(int clave, int cantidad, int dia) {
    return obtenerPrecioProducto(clave) * cantidad;
}

float calcularSubtotalTicket(Ticket ticket) {
    return 0.0f;
}

void establecerTotalTicket(Ticket *ticket, int dia) {
    float IVA = 0.16;

    int productos[7] = {
        ticket->cafe_americano,
        ticket->capuchino,
        ticket->te_chai,
        ticket->frappe,
        ticket->sandwhich,
        ticket->pan_dulce,
        ticket->ensalada
    };
    
    for (int i = 0; i < 7; i++) {
        ticket->subtotal += calcularPrecioProductos(i + 1, productos[i], dia) * calcularDescuentoProducto(i + 1, productos[i], dia);
    }

    ticket->subtotal += ticket->propina;
    ticket->total = ticket->subtotal + ticket->subtotal * IVA;
}

void imprimirNombreArticuloTicket(int clave) {
    switch (clave) {
        case 1: printf("Café americano"); break;
        case 2: printf("Capuchino"); break;
        case 3: printf("Té chai"); break;
        case 4: printf("Frappé"); break;
        case 5: printf("Sándwhich"); break;
        case 6: printf("Pan dulce"); break;
        case 7: printf("Ensalada"); break;
    }
}

void imprimirArticuloTicket(int clave, int cantidad, int dia) {
    if (cantidad) {
        printf("| x%d ", cantidad);
        imprimirNombreArticuloTicket(clave);
        printf("\r\033[39C|  $%g  ", obtenerPrecioProducto(clave));
        printf("\r\033[48C|  $%g", calcularPrecioProductos(clave, cantidad, dia));
        printf("\r\033[72C|\n");
        if (productoTieneDescuento(clave, dia)) {
            printf("| Descuento");
            printf("\r\033[39C| -$%g  ", calcularDescuentoProducto(clave, cantidad, dia));
            printf("\r\033[48C| -$%g", calcularDescuentoProducto(clave, cantidad, dia) * cantidad);
            printf("\r\033[72C|\n");
        }
    }
}

void imprimirTicket(Ticket ticket, int dia) {
    puts("  TICKET                                 UNIDAD   TOTAL");
    int productos[7] = {
        ticket.cafe_americano,
        ticket.capuchino,
        ticket.te_chai,
        ticket.frappe,
        ticket.sandwhich,
        ticket.pan_dulce,
        ticket.ensalada
    };

    for (int i = 1; i <= 7; i++) {
        imprimirArticuloTicket(i, productos[i - 1], dia);
    }

    puts("\n");
}

bool validarClave(int clave) {
    return clave >= 1 && clave <= 7;
}

int main(int argc, char* argv[]) {
    bool running = true;

    while (running) {
        limpiarPantalla();
        printf("%s\n"," _____ _____ _____ _____    ____  _____ _____ ");
        printf("%s\n","| __  |  |  |   __|   | |  |    \\|     |  _  |");
        printf("%s\n","| __ -|  |  |   __| | | |  |  |  |-   -|     |");
        printf("%s\n","|_____|_____|_____|_|___|  |____/|_____|__|__|\n");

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

        int opcionMenu = 0;
        while (opcionMenu != 4) {
            limpiarPantalla();
            imprimirTitulo();
            imprimirPromociones(dia);

            imprimirMenu();
            do {
                printf("                > ");
                char *_opcion = input();
                opcionMenu = atoi(_opcion);

                if (!(opcionMenu >= 1 && opcionMenu <= 3)) {
                    puts("\e[0;31m                Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
                }
            } while (!(opcionMenu >= 1 && opcionMenu <= 3));

            switch (opcionMenu) {
                case 1:
                    {
                        // Inicializar un ticket
                        Ticket ticket = {};

                        bool creandoTicket = true;

                        int opcionTicket = 0;
                        while (creandoTicket) {
                            limpiarPantalla();
                            imprimirTitulo();
                            imprimirTicket(ticket, dia);
                            imprimirMenuTicket();
                            do {
                                printf("  > ");
                                char *_opcionTicket = input();
                                opcionTicket = atoi(_opcionTicket);

                                if (!(opcionTicket >= 1 && opcionTicket <= 5)) {
                                    puts("\e[0;31m  Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
                                }
                            } while (!(opcionTicket >= 1 && opcionTicket <= 5));

                            switch (opcionTicket) {
                                case 1:
                                    {
                                        puts("\e[0;33m  Introduce la clave del producto:\e[0m");
                                        int clave;
                                        do {
                                            printf("  > ");
                                            char *_clave = input();
                                            clave = atoi(_clave);
                                            
                                            if (!validarClave(clave)) {
                                                puts("\e[0;31m  Clave desconocida.\x1b[A\33[2K\x1b[A\e[0m");
                                            }
                                        } while (!validarClave(clave));

                                        puts("\e[0;33m  Introduce la cantidad de piezas:\e[0m");
                                        int cantidad;
                                        do {
                                            printf("  > ");
                                            char *_cantidad = input();
                                            cantidad = atoi(_cantidad);
                                            
                                            if (!(cantidad >= 0 && cantidad <= 20)) {
                                                puts("\e[0;31m  Cantidad inválida.\x1b[A\33[2K\x1b[A\e[0m");
                                            }
                                        } while (!(cantidad >= 0 && cantidad <= 20));

                                        switch (clave) {
                                            case 1: ticket.cafe_americano += cantidad; break;
                                            case 2: ticket.capuchino += cantidad; break;
                                            case 3: ticket.te_chai += cantidad; break;
                                            case 4: ticket.frappe += cantidad; break;
                                            case 5: ticket.sandwhich += cantidad; break;
                                            case 6: ticket.pan_dulce += cantidad; break;
                                            case 7: ticket.ensalada += cantidad; break;
                                        }
                                        break;
                                    }
                                case 2:
                                    {
                                        int propinaOpcion = 0;

                                        puts("\e[0;32m  Indica el porcentaje de propina:\n  \e[0;34m1. 0%  2. 10%  3. 15%  4. 20%");
                                        do {
                                            printf("\e[0m  > ");
                                            char *_propinaOpcion = input();
                                            propinaOpcion = atoi(_propinaOpcion);

                                            if (!(propinaOpcion >= 1 && propinaOpcion <= 4)) {
                                                puts("\e[0;31m  Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
                                            }
                                        } while (!(propinaOpcion >= 1 && propinaOpcion <= 4));
                                        break;
                                    }
                                case 3:
                                    {
                                        int metodoOpcion = 0;

                                        puts("\e[0;33m  Indica el método de pago:\n  \e[0;34m1. Efectivo  2. Tarjeta");
                                        do {
                                            printf("\e[0m  > ");
                                            char *_metodoOpcion = input();
                                            metodoOpcion = atoi(_metodoOpcion);

                                            if (!(metodoOpcion == 1 || metodoOpcion == 2)) {
                                                puts("\e[0;31m  Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
                                            }
                                        } while (!(metodoOpcion == 1 || metodoOpcion == 2));

                                        if (metodoOpcion == 1) {
                                            float efectivo = 0;
                                            
                                            puts("\e[0;33m  Ingresa el efectivo:");
                                            do {
                                                printf("\e[0m  > ");
                                                char *_efectivo = input();
                                                efectivo = atoi(_efectivo);

                                                if (!(efectivo > 0)) {
                                                    puts("\e[0;31m  Cantidad inválida.\x1b[A\33[2K\x1b[A\e[0m");
                                                }
                                            } while (!(efectivo > 0));
                                        }

                                        break;
                                    }
                                case 4:
                                    {

                                        printf("\e[0;31m  ¿ CANCELAR COMPRA ? \e[0;33mY / N\e[0m\n  \e[0m> ");
                                        char *yn = input();
                                        if (yn[0] == 'y' || yn[0] == 'Y') {
                                            creandoTicket = false;
                                        }

                                        break;
                                    }
                            }
                        }
                        break;
                    }
            }
        }

        printf("\e[0;32m                Presiona cualquier tecla...\e[0m");
        getchar();
    }
}
