#ifndef ADC_REGISTER_H
#define ADC_REGISTER_H

#define ADMUX (*(volatile u8 *)(0x27))

#define ADMUX_REFS1 7 // refrence selection bit1
#define ADMUX_REFS0 6 // refrence selection bit0
#define ADMUX_ADLAR 5 // ADC left adjust result

#define ADCSRA (*(volatile u8 *)(0x26)) // ADC control and status register A

#define ADCSRA_ADEN 7  // ADC Enable
#define ADCSRA_ADSC 6  // start converstion
#define ADCSRA_ADATE 5 // auto trigger enable
#define ADCSRA_ADIF 4  // interrupt flag
#define ADCSRA_ADIE 3  // interrupr enable
#define ADCSRA_ADPS2 2 // Prescaler bit2
#define ADCSRA_ADPS1 1 // Prescaler bit1
#define ADCSRA_ADPS0 0 // Prescaler bit0

#define ADCH (*(volatile u8 *)(0x25)) // ADC High Register
#define ADCL (*(volatile u8 *)(0x24)) // ADC Low Register

#define ADC_DATA (*(volatile u16 *)(0x24)) // ADC Resgiter ( ADCH + ADCL)

#endif