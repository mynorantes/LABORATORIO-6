/*
 * PRELAB-6.c
 *
 * Fecha: 4/20/2026
 * Author : Mynor Orantes Gonzalez
 *
 * Laboratorio 6: Comunicación UART
 * Objetivo: Enviar y recibir caracteres 
 */ 

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

// --- Prototipos de funciones ---
void init_uart(uint16_t ubrr);
void uart_transmit(char data);
char uart_receive(void);
void actualizar_leds(char dato);
void init_ports(void);

int main(void) {
    // Inicialización del sistema
    init_ports();
    init_uart(103); // 9600 baudios para un cristal de 16MHz

    while (1) {
        // --- PARTE 1: Enviar carácter al presionar el botón ---
        if (!(PIND & (1 << PIND2))) {
            _delay_ms(50); // Debounce para evitar rebotes
            if (!(PIND & (1 << PIND2))) {
                uart_transmit('U'); 
                uart_transmit('A');
                uart_transmit('R');
                uart_transmit('T');
                uart_transmit('\n');
                
                while (!(PIND & (1 << PIND2))); 
            }
        }

        // --- PARTE 2: Recibir carácter y mostrar en LEDs ---
        if (UCSR0A & (1 << RXC0)) {
            char recibido = UDR0;    
            actualizar_leds(recibido); 
            uart_transmit(recibido);   
        }
    }
}

// --- Configuración de Entradas y Salidas ---
void init_ports(void) {
    DDRD |= (1 << DDD5) | (1 << DDD6) | (1 << DDD7);
    DDRD &= ~(1 << DDD2); 
    DDRB |= 0x1F; 
    PORTD |= (1 << PD2);
    DDRC &= ~(1 << DDC0);
}

// --- Lógica de control de LEDs ---
void actualizar_leds(char dato) {
    // 1. Manejo de PORTD (Pins 5, 6, 7)
    PORTD &= ~((1 << PD5) | (1 << PD6) | (1 << PD7));
    if (dato & 0x01) PORTD |= (1 << PD5);
    if (dato & 0x02) PORTD |= (1 << PD6);
    if (dato & 0x04) PORTD |= (1 << PD7);

    // 2. Manejo de PORTB (Pins 0 a 4)
    PORTB &= ~0x1F; 
    PORTB |= ( (dato >> 3) & 0x1F ); 
}

// --- Funciones del Periférico UART ---
void init_uart(uint16_t ubrr) {
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (3 << UCSZ00);
}

void uart_transmit(char data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

char uart_receive(void) {
    while (!(UCSR0A & (1 << RXC0)));
    return UDR0;
}