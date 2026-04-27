/*
 * Postlaboratorio6.c
 * Fecha: 4/20/2026
 * Author : Mynor Orantes Gonzalez
 * Laboratorio 6: Comunicación UART
 * Objetivo: Enviar y recibir caracteres 
 */ 

#include "UART.h"
#include <util/delay.h>
#include <stdio.h> // Para formatear el texto del potenciómetro

// Prototipos de funciones de hardware
void init_ports(void);
void init_adc(void);
uint16_t read_adc(uint8_t channel);
void actualizar_leds(char dato);

int main(void) {
	char buffer[20]; // Espacio para convertir el valor del POT a texto
	
	init_ports();
	init_adc();
	init_uart(103);

	cadena("--- POSLAB 6: UART + ADC PC0 ---\r\n");

	while (1) {
		// PARTE 1: Al presionar botón en D2, lee PC0 y envía por UART
		if (!(PIND & (1 << PIND2))) {
			_delay_ms(50);
			if (!(PIND & (1 << PIND2))) {
				uint16_t val_adc = read_adc(0); // Leemos el canal 0 (PC0)
				
				// Formateamos el mensaje
				sprintf(buffer, "Potenciometro: %d\r\n", val_adc);
				cadena(buffer);
				
				while (!(PIND & (1 << PIND2))); // Esperar liberación
			}
		}

		// PARTE 2: Recibir carácter para los LEDs (Eco incluido)
		if (UCSR0A & (1 << RXC0)) {
			char recibido = UDR0;
			actualizar_leds(recibido);
			
			cadena("Recibido ASCII: ");
			uart_transmit(recibido);
			cadena("\r\n");
		}
	}
}

void init_ports(void) {
	// LEDs: Bit 0-2 (PD5-7), Bit 3-7 (PB0-4)
	DDRD |= (1 << DDD5) | (1 << DDD6) | (1 << DDD7);
	DDRB |= 0x1F;
	
	// Botón D2
	DDRD &= ~(1 << DDD2);
	PORTD |= (1 << PD2);
	
	// PC0 como entrada analógica (Seguridad)
	DDRC &= ~(1 << DDC0);
}

void init_adc(void) {
	// Referencia: AVCC con capacitor externo en AREF
	// Justificación: Derecha (10 bits)
	ADMUX = (1 << REFS0);
	
	// Habilitar ADC y Prescaler de 128 (16MHz/128 = 125kHz)
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t read_adc(uint8_t channel) {
	// Seleccionar canal 
	ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
	
	// Iniciar conversión
	ADCSRA |= (1 << ADSC);
	
	// Esperar a que termine (bit ADSC vuelve a 0)
	while (ADCSRA & (1 << ADSC));
	
	return ADC; // Retorna el valor de 10 bits
}

void actualizar_leds(char dato) {
	// Mapeo PD5-7
	PORTD &= ~((1 << PD5) | (1 << PD6) | (1 << PD7));
	if (dato & 0x01) PORTD |= (1 << PD5);
	if (dato & 0x02) PORTD |= (1 << PD6);
	if (dato & 0x04) PORTD |= (1 << PD7);

	// Mapeo PB0-4
	PORTB &= ~0x1F;
	PORTB |= ( (dato >> 3) & 0x1F );
}