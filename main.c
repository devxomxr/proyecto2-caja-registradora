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

// Catalogo
#define NUM_PRODUCTOS 7
#define CLAVE_ULTIMO_CAFE 2
#define CLAVE_ULTIMA_BEBIDA 4

#define PRECIO_CAFE_AMERICANO 35.0f
#define PRECIO_CAPUCHINO 48.0f
#define PRECIO_TE_CHAI 42.0f
#define PRECIO_FRAPPE 65.0f
#define PRECIO_SANDWICH 70.0f
#define PRECIO_PAN_DULCE 22.0f
#define PRECIO_ENSALADA 85.0f

// Tamaños y extras de las bebidas
#define TAMANO_CHICO 1
#define TAMANO_MEDIANO 2
#define TAMANO_GRANDE 3
#define RECARGO_MEDIANO 8.0f
#define RECARGO_GRANDE 15.0f
#define EXTRA_LECHE_VEGETAL 12.0f
#define EXTRA_SHOT 10.0f

// Limites de captura
#define CANTIDAD_MINIMA 1
#define CANTIDAD_MAXIMA 20

// Descuentos, impuestos y pago
#define DESCUENTO_ALIMENTOS 0.15f
#define DESCUENTO_BEBIDAS 0.10f
#define MONTO_DESCUENTO_EXTRA 300.0f
#define DESCUENTO_EXTRA 0.05f
#define IVA_TASA 0.16f
#define MINIMO_TARJETA 50.0f
#define EPSILON 0.0001f

#define NUM_PROPINAS 4
const int PROPINAS[NUM_PROPINAS] = {0, 10, 15, 20};

#define NUM_DENOMINACIONES 9
#define MINIMO_BILLETE 20
const int DENOMINACIONES[NUM_DENOMINACIONES] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

typedef struct Ticket {
    int cafe_americano;
    int capuchino;
    int te_chai;
    int frappe;
    int sandwhich;
    int pan_dulce;
    int ensalada;

    // Importe adicional (tamaño y extras) acumulado por producto
    float extras[NUM_PRODUCTOS];

    int porcentaje_propina;
    int metodo_pago; // 0 = sin elegir, 1 = efectivo, 2 = tarjeta
    float efectivo_recibido;

    float propina;
    float descuento_promo;
    float descuento_monto;
    float iva;
    float venta_bebidas;
    float venta_alimentos;
    float subtotal;
    float total;
} Ticket;

// Acumulados del turno para el corte de caja
typedef struct Corte {
    int tickets;
    float venta_bebidas;
    float venta_alimentos;
    float ticket_mas_alto;
    float total_propinas;
    float total_efectivo;
    float total_tarjeta;
} Corte;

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
        if (counter + 2 >= allocated) {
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

    // Terminar el bufer con NULL (quitando el salto de linea si lo hay)
    if (counter > 0 && string[counter - 1] == '\n') {
        counter--;
    }
    string[counter] = '\0';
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
    printf("%s", "JUEVES y VIERNES -10% en bebidas.\e[0m\n");

    printf("%s", "     Subtotal de $300 o mas: -5% adicional.\n\n");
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

// Espera a que el usuario presione enter. No recibe ni devuelve nada.
void pausar() {
    printf("\e[0;32m  Presiona cualquier tecla...\e[0m");
    free(input());
}

// Muestra un mensaje de error y espera. Recibe el mensaje, no devuelve nada.
void mostrarAviso(const char *mensaje) {
    printf("\e[0;31m  %s\e[0m\n", mensaje);
    pausar();
}

// Pregunta Y / N hasta recibir una respuesta valida.
// Recibe el texto de la pregunta. Devuelve true si la respuesta fue Y.
bool preguntarSiNo(const char *pregunta) {
    char *respuesta;
    bool valida;

    printf("\e[0;33m%s \e[0;34mY / N\e[0m\n", pregunta);
    do {
        printf("  > ");
        respuesta = input();
        valida = (respuesta[0] == 'y' || respuesta[0] == 'Y' || respuesta[0] == 'n' || respuesta[0] == 'N')
                 && respuesta[1] == '\0';

        if (!valida) {
            puts("\e[0;31m  Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
        }
    } while (!valida);

    bool afirmativo = (respuesta[0] == 'y' || respuesta[0] == 'Y');
    free(respuesta);
    return afirmativo;
}

bool productoTieneDescuento(int clave, int dia) {
    return (dia >= 1 && dia <= 3 && clave >= 5 && clave <= 7) || (dia >= 4 && dia <= 5 && clave >= 1 && clave <= 4);
}

float obtenerPrecioProducto(int clave) {
    switch (clave) {
        case 1: return PRECIO_CAFE_AMERICANO;
        case 2: return PRECIO_CAPUCHINO;
        case 3: return PRECIO_TE_CHAI;
        case 4: return PRECIO_FRAPPE;
        case 5: return PRECIO_SANDWICH;
        case 6: return PRECIO_PAN_DULCE;
        case 7: return PRECIO_ENSALADA;
        default: return 0;
    }
}

// Calcula el cargo adicional por unidad de una bebida.
// Recibe tamaño (1 chico, 2 mediano, 3 grande) y si lleva leche vegetal y shot extra.
float calcularAdicionalBebida(int tamano, bool leche, bool shot) {
    float adicional = 0.0f;

    if (tamano == TAMANO_MEDIANO) {
        adicional += RECARGO_MEDIANO;
    }
    else if (tamano == TAMANO_GRANDE) {
        adicional += RECARGO_GRANDE;
    }

    if (leche) {
        adicional += EXTRA_LECHE_VEGETAL;
    }
    if (shot) {
        adicional += EXTRA_SHOT;
    }

    return adicional;
}

// Descuento de la promocion del dia sobre el importe de un producto.
// Recibe la clave, el importe (precio por cantidad mas extras) y el dia.
float calcularDescuentoProducto(int clave, float importe, int dia) {
    if (dia >= 1 && dia <= 3) {
        // Alimentos
        if (clave >= 5 && clave <= 7) {
            return importe * DESCUENTO_ALIMENTOS;
        }
    }
    else if (dia == 4 || dia == 5) {
        // Bebidas
        if (clave >= 1 && clave <= 4) {
            return importe * DESCUENTO_BEBIDAS;
        }
    }

    // No tiene descuento
    return 0.0f;
}

float calcularPrecioProductos(int clave, int cantidad, float adicional) {
    return obtenerPrecioProducto(clave) * cantidad + adicional;
}

// Subtotal del ticket antes de cualquier descuento
float calcularSubtotalTicket(Ticket ticket) {
    int productos[NUM_PRODUCTOS] = {
        ticket.cafe_americano,
        ticket.capuchino,
        ticket.te_chai,
        ticket.frappe,
        ticket.sandwhich,
        ticket.pan_dulce,
        ticket.ensalada
    };

    float subtotal = 0.0f;
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        subtotal += calcularPrecioProductos(i + 1, productos[i], ticket.extras[i]);
    }

    return subtotal;
}

// Calcula descuentos, IVA, propina y total del ticket (en ese orden).
void establecerTotalTicket(Ticket *ticket, int dia) {
    int productos[NUM_PRODUCTOS] = {
        ticket->cafe_americano,
        ticket->capuchino,
        ticket->te_chai,
        ticket->frappe,
        ticket->sandwhich,
        ticket->pan_dulce,
        ticket->ensalada
    };

    float bebidas = 0.0f;
    float alimentos = 0.0f;
    ticket->descuento_promo = 0.0f;

    // 1. Promocion del dia
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        float importe = calcularPrecioProductos(i + 1, productos[i], ticket->extras[i]);
        float descuento = calcularDescuentoProducto(i + 1, importe, dia);

        ticket->descuento_promo += descuento;
        if (i + 1 <= CLAVE_ULTIMA_BEBIDA) {
            bebidas += importe - descuento;
        }
        else {
            alimentos += importe - descuento;
        }
    }

    // 2. Descuento por monto sobre el subtotal ya con la promocion
    float subtotalPromo = bebidas + alimentos;
    float tasaMonto = 0.0f;
    if (subtotalPromo + EPSILON >= MONTO_DESCUENTO_EXTRA) {
        tasaMonto = DESCUENTO_EXTRA;
    }
    ticket->descuento_monto = subtotalPromo * tasaMonto;
    ticket->venta_bebidas = bebidas - bebidas * tasaMonto;
    ticket->venta_alimentos = alimentos - alimentos * tasaMonto;
    ticket->subtotal = ticket->venta_bebidas + ticket->venta_alimentos;

    // 3. Propina y 4. IVA (la propina no lleva IVA)
    ticket->propina = ticket->subtotal * ticket->porcentaje_propina / 100.0f;
    ticket->iva = ticket->subtotal * IVA_TASA;

    // 5. Total redondeado al peso entero mas cercano
    ticket->total = (float)(int)(ticket->subtotal + ticket->iva + ticket->propina + 0.5f + EPSILON);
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

void imprimirArticuloTicket(int clave, int cantidad, float adicional, int dia) {
    if (cantidad) {
        float importe = calcularPrecioProductos(clave, cantidad, adicional);

        printf("| x%d ", cantidad);
        imprimirNombreArticuloTicket(clave);
        printf("\r\033[39C| $%.2f ", importe / cantidad);
        printf("\r\033[48C| $%.2f", importe);
        printf("\r\033[72C|\n");
        if (productoTieneDescuento(clave, dia)) {
            float descuento = calcularDescuentoProducto(clave, importe, dia);

            printf("| Descuento");
            printf("\r\033[39C| -$%.2f ", descuento / cantidad);
            printf("\r\033[48C| -$%.2f", descuento);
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
        imprimirArticuloTicket(i, productos[i - 1], ticket.extras[i - 1], dia);
    }

    // Resumen de importes (solo si ya hay productos)
    if (ticket.total > 0) {
        char etiqueta[40];

        puts("");
        printf("  %-30s $%.2f\n", "Subtotal", calcularSubtotalTicket(ticket));
        if (ticket.descuento_promo > 0) {
            printf("  %-32s -$%.2f\n", "Promoción del día", ticket.descuento_promo);
        }
        if (ticket.descuento_monto > 0) {
            snprintf(etiqueta, sizeof(etiqueta), "Descuento por monto (%.0f%%)", DESCUENTO_EXTRA * 100);
            printf("  %-30s -$%.2f\n", etiqueta, ticket.descuento_monto);
        }
        printf("  %-30s $%.2f\n", "Subtotal con descuentos", ticket.subtotal);
        snprintf(etiqueta, sizeof(etiqueta), "IVA (%.0f%%)", IVA_TASA * 100);
        printf("  %-30s $%.2f\n", etiqueta, ticket.iva);
        snprintf(etiqueta, sizeof(etiqueta), "Propina (%d%%)", ticket.porcentaje_propina);
        printf("  %-30s $%.2f\n", etiqueta, ticket.propina);
        printf("  \e[1m%-30s $%.2f\e[0m\n", "TOTAL", ticket.total);

        if (ticket.metodo_pago == 1) {
            printf("  %-30s Efectivo ($%.2f)\n", "Pago", ticket.efectivo_recibido);
        }
        else if (ticket.metodo_pago == 2) {
            printf("  %-30s Tarjeta\n", "Pago");
        }
    }

    puts("\n");
}

// Imprime el cambio desglosado en billetes y monedas. Recibe el cambio en pesos enteros.
void imprimirCambio(int cambio) {
    for (int i = 0; i < NUM_DENOMINACIONES; i++) {
        int piezas = cambio / DENOMINACIONES[i];
        cambio = cambio % DENOMINACIONES[i];

        if (piezas > 0) {
            printf("    %d x %s de $%d\n", piezas, DENOMINACIONES[i] >= MINIMO_BILLETE ? "billete" : "moneda", DENOMINACIONES[i]);
        }
    }
}

// Suma un ticket finalizado a los acumulados del turno.
// Recibe el corte por referencia (lo modifica) y el ticket vendido.
void registrarVentaCorte(Corte *corte, Ticket ticket) {
    corte->tickets++;
    corte->venta_bebidas += ticket.venta_bebidas;
    corte->venta_alimentos += ticket.venta_alimentos;
    corte->total_propinas += ticket.propina;

    if (ticket.total > corte->ticket_mas_alto) {
        corte->ticket_mas_alto = ticket.total;
    }

    if (ticket.metodo_pago == 1) {
        corte->total_efectivo += ticket.total;
    }
    else {
        corte->total_tarjeta += ticket.total;
    }
}

// Muestra el corte de caja del turno. Recibe los acumulados del turno.
void imprimirCorte(Corte corte) {
    float totalCobrado = corte.total_efectivo + corte.total_tarjeta;
    float ticketPromedio = 0.0f;

    // Evitar dividir entre cero si no hubo ventas
    if (corte.tickets > 0) {
        ticketPromedio = totalCobrado / corte.tickets;
    }

    puts("                 CORTE DE CAJA\n");
    printf("        %-30s %d\n", "Tickets", corte.tickets);
    printf("        %-30s $%.2f\n", "Venta total (antes de IVA)", corte.venta_bebidas + corte.venta_alimentos);
    printf("        %-30s $%.2f\n", "Venta de bebidas", corte.venta_bebidas);
    printf("        %-30s $%.2f\n", "Venta de alimentos", corte.venta_alimentos);
    printf("        %-30s $%.2f\n", "Ticket promedio", ticketPromedio);
    printf("        %-31s $%.2f\n", "Ticket más alto", corte.ticket_mas_alto);
    printf("        %-30s $%.2f\n", "Total de propinas", corte.total_propinas);
    printf("        %-30s $%.2f\n", "Cobrado en efectivo", corte.total_efectivo);
    printf("        %-30s $%.2f\n", "Cobrado con tarjeta", corte.total_tarjeta);
    puts("");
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

        // Acumulados del turno para el corte de caja
        Corte corte = {};

        int opcionMenu = 0;
        while (opcionMenu != 3) {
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
                            // Mantener los importes del ticket actualizados
                            establecerTotalTicket(&ticket, dia);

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
                                            
                                            if (!(cantidad >= CANTIDAD_MINIMA && cantidad <= CANTIDAD_MAXIMA)) {
                                                puts("\e[0;31m  Cantidad inválida.\x1b[A\33[2K\x1b[A\e[0m");
                                            }
                                        } while (!(cantidad >= CANTIDAD_MINIMA && cantidad <= CANTIDAD_MAXIMA));

                                        // Las bebidas piden tamaño y los cafés aceptan extras
                                        float adicional = 0.0f;
                                        if (clave <= CLAVE_ULTIMA_BEBIDA) {
                                            int tamano = 0;
                                            bool leche = false;
                                            bool shot = false;

                                            puts("\e[0;33m  Indica el tamaño:\n  \e[0;34m1. Chico  2. Mediano (+$8)  3. Grande (+$15)");
                                            do {
                                                printf("\e[0m  > ");
                                                char *_tamano = input();
                                                tamano = atoi(_tamano);

                                                if (!(tamano >= TAMANO_CHICO && tamano <= TAMANO_GRANDE)) {
                                                    puts("\e[0;31m  Opcion invalida.\x1b[A\33[2K\x1b[A\e[0m");
                                                }
                                            } while (!(tamano >= TAMANO_CHICO && tamano <= TAMANO_GRANDE));

                                            if (clave <= CLAVE_ULTIMO_CAFE) {
                                                leche = preguntarSiNo("  ¿Leche vegetal (+$12)?");
                                                shot = preguntarSiNo("  ¿Shot extra (+$10)?");
                                            }

                                            adicional = calcularAdicionalBebida(tamano, leche, shot) * cantidad;
                                        }

                                        switch (clave) {
                                            case 1: ticket.cafe_americano += cantidad; break;
                                            case 2: ticket.capuchino += cantidad; break;
                                            case 3: ticket.te_chai += cantidad; break;
                                            case 4: ticket.frappe += cantidad; break;
                                            case 5: ticket.sandwhich += cantidad; break;
                                            case 6: ticket.pan_dulce += cantidad; break;
                                            case 7: ticket.ensalada += cantidad; break;
                                        }
                                        ticket.extras[clave - 1] += adicional;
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

                                        ticket.porcentaje_propina = PROPINAS[propinaOpcion - 1];
                                        break;
                                    }
                                case 3:
                                    {
                                        // El pago depende del total, hace falta capturar productos primero
                                        if (ticket.total <= 0) {
                                            mostrarAviso("Captura al menos un producto antes de elegir el pago.");
                                            break;
                                        }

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

                                                if (efectivo <= 0) {
                                                    puts("\e[0;31m  Cantidad inválida.\x1b[A\33[2K\x1b[A\e[0m");
                                                }
                                                else if (efectivo < ticket.total) {
                                                    puts("\e[0;31m  Efectivo insuficiente.\x1b[A\33[2K\x1b[A\e[0m");
                                                }
                                            } while (!(efectivo >= ticket.total));

                                            ticket.efectivo_recibido = efectivo;
                                            ticket.metodo_pago = 1;
                                        }
                                        else if (ticket.total < MINIMO_TARJETA) {
                                            mostrarAviso("La tarjeta solo se acepta con total de $50 o más.");
                                        }
                                        else {
                                            ticket.metodo_pago = 2;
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
                                case 5:
                                    {
                                        // Validar que la compra se pueda cerrar
                                        if (ticket.total <= 0) {
                                            mostrarAviso("El ticket está vacío.");
                                            break;
                                        }
                                        if (ticket.metodo_pago == 0) {
                                            mostrarAviso("Falta elegir el método de pago.");
                                            break;
                                        }
                                        // El total pudo cambiar despues de elegir el pago
                                        if (ticket.metodo_pago == 2 && ticket.total < MINIMO_TARJETA) {
                                            ticket.metodo_pago = 0;
                                            mostrarAviso("La tarjeta solo se acepta con total de $50 o más. Elige otro método.");
                                            break;
                                        }
                                        if (ticket.metodo_pago == 1 && ticket.efectivo_recibido < ticket.total) {
                                            ticket.metodo_pago = 0;
                                            mostrarAviso("El efectivo ya no alcanza para el total. Captura el pago otra vez.");
                                            break;
                                        }

                                        // Compra finalizada: ticket, pago y cambio
                                        limpiarPantalla();
                                        imprimirTitulo();
                                        imprimirTicket(ticket, dia);
                                        if (ticket.metodo_pago == 1) {
                                            int cambio = (int)(ticket.efectivo_recibido - ticket.total + 0.5f);

                                            printf("  Cambio: $%.2f\n", (float)cambio);
                                            imprimirCambio(cambio);
                                        }
                                        puts("\e[0;32m\n  ¡Gracias por su compra!\e[0m\n");

                                        registrarVentaCorte(&corte, ticket);
                                        pausar();
                                        creandoTicket = false;
                                        break;
                                    }
                            }
                        }
                        break;
                    }
                case 2:
                case 3:
                    {
                        // Corte de caja (la opcion 3 lo muestra al cerrar el turno)
                        limpiarPantalla();
                        imprimirTitulo();
                        imprimirCorte(corte);
                        if (opcionMenu == 2) {
                            pausar();
                        }
                        break;
                    }
            }
        }

        printf("\e[0;32m                Presiona cualquier tecla...\e[0m");
        getchar();

        // Permite abrir otro turno sin reiniciar el programa
        running = preguntarSiNo("  ¿Abrir otro turno?");
    }
}

