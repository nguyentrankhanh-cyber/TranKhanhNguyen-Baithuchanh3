#include "stm32f10x.h"

void delay(void){
    for(int i=0; i<500000; i++);
}

char receiveChar(void){
    while(!(USART1->SR & (1 << 5)));    
    return (char)(USART1->DR & 0xFF);
}

void sendChar(char c){
    while(!(USART1->SR & (1 << 7)));    
    USART1->DR = c;
}

void sendString(char *s){
    while(*s) sendChar(*s++);
}

int main(void){
    RCC->APB2ENR |= (1 << 4) | (1 << 2) | (1 << 0) | (1 << 14);

    GPIOC->CRL &= ~(0xF << 24);
    GPIOC->CRL |=  (0x1 << 24);

    GPIOA->CRH &= ~(0xF << 4);
    GPIOA->CRH |=  (0xB << 4);

    GPIOA->CRH &= ~(0xF << 8);
    GPIOA->CRH |=  (0x4 << 8);

    USART1->BRR = 0x1D4C;
    USART1->CR1 |= (1 << 13) | (1 << 3) | (1 << 2);

    uint8_t ledpin = 0;

    while(1){
        char c = receiveChar();
        if(c == '0'){
            GPIOC->ODR = (1 << 6);
						ledpin = 0;
        }
        else if(c == '1'){
            GPIOC->ODR &= ~(1 << 6);  
            ledpin = 1;
        }
        else if(c == '?'){
            if(ledpin){
                sendString("Current LED state:ON\r\n");
            } else {
                sendString("Current LED state:OFF\r\n");
            }
        }
    }
}
