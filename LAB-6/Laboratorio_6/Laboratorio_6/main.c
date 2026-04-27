/*
 * Laboratorio_6.c
 * Fecha: 4/20/2026
 * Author : Mynor Orantes Gonzalez
 * Laboratorio 6: Comunicación UART
 * Objetivo: Enviar y recibir caracteres 
 */ 

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

// --- Prototipos de funciones ---
void init_uart(uint16_t ubrr);
void uart_transmit(char data);
void cadena(char txt[]);      
void actualizar_leds(char dato);
void init_ports(void);

int main(void) {
    // 1. Inicialización
    init_ports();
    init_uart(103); // Configuración para 9600 baudios
    cadena("Laboratorio 6 \n");

    while (1) {
        // --- PARTE 1: Enviar cadena al presionar botón (PD2) ---
        if (!(PIND & (1 << PIND2))) {
            _delay_ms(50); 
            if (!(PIND & (1 << PIND2))) {
                cadena("Hola, este es el mensaje del Lab 6\r\n");
                while (!(PIND & (1 << PIND2))); 
            }
        }

        // --- PARTE 2: Recibir carácter y actualizar LEDs ---
        if (UCSR0A & (1 << RXC0)) {
            char recibido = UDR0;
            actualizar_leds(recibido); 
            cadena("Recibido: ");
            uart_transmit(recibido);
            uart_transmit('\n');
            uart_transmit('\r');
        }
    }
}

// --- IMPLEMENTACIÓN DE FUNCIONES ---
void cadena(char txt[]) {
    int i = 0;
    while (txt[i] != '\0') {  
        uart_transmit(txt[i]);
        i++;
    }
}

void init_uart(uint16_t ubrr) {
    // Configurar baud rate
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;
    // Habilitar RX y TX
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (3 << UCSZ00);
}

void uart_transmit(char data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void init_ports(void) {
    DDRD |= (1 << DDD5) | (1 << DDD6) | (1 << DDD7);
    DDRB |= 0x1F; 
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PD2);
    DDRC &= ~(1 << DDC0);
   
   
   
}

void actualizar_leds(char dato) {
    PORTD &= ~((1 << PD5) | (1 << PD6) | (1 << PD7));
    if (dato & 0x01) PORTD |= (1 << PD5);
    if (dato & 0x02) PORTD |= (1 << PD6);
    if (dato & 0x04) PORTD |= (1 << PD7);

    PORTB &= ~0x1F; 
    PORTB |= ( (dato >> 3) & 0x1F ); 
}