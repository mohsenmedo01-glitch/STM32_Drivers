
#include "MCAL/USART/Interface.h"
#include "MCAL/USART/Config.h"
#include "MCAL/NVIC/NVIC_Interface.h"

int main(void)
{
    /* # Configure USART GPIO */
    Mcal_USART1_enuGPIOConfig();

    /* # Initialize USART */
    Mcal_USART_INTT(&USART_Config);

    /* # Enable USART */
    USART1_Enable();

    /* # Enable USART1 Interrupt */
    Mcal_NVIC_EnableIRQ(37U);

    /* # Start Receiver */
    Mcal_USART1_Receive_IT((u8 *)&ReceivedByte);

    /* # Send Character */
    Mcal_USART1_Transmit_IT('A');

    while (1)
    {
    }
}
