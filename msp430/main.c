#include <msp430.h>

// state machine states
typedef enum {
    EST_IDLE,          // waiting for incoming data
    EST_PROCESAR,      // check what command it is
    EST_ENVIAR,        // send response back
    EST_LIMPIAR        // clean up buffers
} Estado;

void UART_enviar_cadena(char* cadena);

// shared variables between main and interrupt
volatile char buffer[32];
volatile unsigned int indice = 0;
volatile unsigned int comando_listo = 0;
volatile Estado estado_actual = EST_IDLE;

int main(void)
{
    // disable watchdog
    WDTCTL = WDTPW | WDTHOLD;

    // configure p2.0 and p2.1 as uart pins
    P2SEL0 &= ~(BIT0 | BIT1);
    P2SEL1 |= BIT0 | BIT1;
    PM5CTL0 &= ~LOCKLPM5;

    // set clock to 8mhz
    CSCTL0_H = CSKEY_H;
    CSCTL1 = DCOFSEL_3 | DCORSEL;
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK;
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;
    CSCTL0_H = 0;

    // uart at 9600 baud
    UCA0CTLW0 = UCSWRST;
    UCA0CTLW0 |= UCSSEL__SMCLK;
    UCA0BRW = 52;                           // calculation for 9600
    UCA0MCTLW |= UCOS16 | UCBRF_1 | 0x4900;
    UCA0CTLW0 &= ~UCSWRST;
    UCA0IE |= UCRXIE;                       // enable rx interrupt

    __bis_SR_register(GIE);                 // enable interrupts

    UART_enviar_cadena("MSP430 ready\r\n");

    // state machine loop
    while(1)
    {
        switch(estado_actual)
        {
            case EST_IDLE:
                // wait for command
                if(comando_listo) {
                    estado_actual = EST_PROCESAR;
                }
                break;

            case EST_PROCESAR:
                // reset flag
                comando_listo = 0;
                estado_actual = EST_ENVIAR;
                break;

            case EST_ENVIAR:
                // delay so arduino can prepare
                __delay_cycles(8000);

                // check what command arrived
                if(buffer[0] == 'H' && buffer[1] == 'O' && buffer[2] == 'L' && buffer[3] == 'A')
                {
                    UART_enviar_cadena("Hello from MSP430!\r\n");
                }
                else if(buffer[0] == 'L' && buffer[1] == 'E' && buffer[2] == 'D')
                {
                    UART_enviar_cadena("LED on\r\n");
                }
                else if(buffer[0] == 'T' && buffer[1] == 'E' && buffer[2] == 'M' && buffer[3] == 'P')
                {
                    UART_enviar_cadena("TEMP: 25c\r\n");
                }
                else
                {
                    // unknown command
                    UART_enviar_cadena("Command: ");
                    UART_enviar_cadena((char*)buffer);
                    UART_enviar_cadena("\r\n");
                }
                estado_actual = EST_LIMPIAR;
                break;

            case EST_LIMPIAR:
                {
                    unsigned int i;
                    // clear buffer
                    for(i = 0; i < 32; i++) {
                        buffer[i] = 0;
                    }
                    indice = 0;
                    estado_actual = EST_IDLE;
                }
                break;
        }
    }
}

// function to send strings via uart
void UART_enviar_cadena(char* cadena)
{
    int i = 0;
    while(cadena[i] != '\0')
    {
        while(!(UCA0IFG & UCTXIFG));    // wait until ready
        UCA0TXBUF = cadena[i];
        __delay_cycles(800);            // delay between bytes
        i++;
    }
}

// interrupt when byte arrives
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=EUSCI_A0_VECTOR
__interrupt void USCI_A0_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(EUSCI_A0_VECTOR))) USCI_A0_ISR (void)
#else
#error Compiler not supported!
#endif
{
    char recibido;

    switch(__even_in_range(UCA0IV, USCI_UART_UCTXCPTIFG))
    {
        case USCI_UART_UCRXIFG:
        {
            recibido = UCA0RXBUF;

            // if enter, command complete
            if(recibido == '\n' || recibido == '\r')
            {
                if(indice > 0) {
                    buffer[indice] = '\0';
                    comando_listo = 1;
                }
                indice = 0;
            }
            // store in buffer
            else if(indice < 31)
            {
                buffer[indice] = recibido;
                indice++;
            }
            else
            {
                // buffer full, reset
                indice = 0;
            }
            break;
        }
        default: break;
    }
}
