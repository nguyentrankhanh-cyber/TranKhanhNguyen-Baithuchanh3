#include "stm32f10x.h"             
#define RCC_APB2ENR   	(*(volatile unsigned int*)0x40021018)
#define USART1_BASE     (APB2PERIPH_BASE + 0x3800)
#define USART1_SR       (*(volatile unsigned int *)(USART1_BASE + 0x00))
#define USART1_DR       (*(volatile unsigned int *)(USART1_BASE + 0x04))
#define USART1_BRR      (*(volatile unsigned int *)(USART1_BASE + 0x08))
#define USART1_CR1      (*(volatile unsigned int *)(USART1_BASE + 0x0C))
#define USART1_CR2      (*(volatile unsigned int *)(USART1_BASE + 0x10))
#define USART1_CR3      (*(volatile unsigned int *)(USART1_BASE + 0x14))
#define GPIOA_CRH   		(*(volatile unsigned int *)(0x40010804))



void senchar(char c){
		while(!(USART1-> SR & (0X1 <<7)));
		USART1-> DR = c;
	}
void sendstring(char *s){
		while(*s)
		senchar(*s++);
}



int main(void){
 RCC->APB2ENR |= (1 << 2);   
 RCC->APB2ENR |= (1 << 0);   
 RCC->APB2ENR |= (1 << 14);  

 GPIOA->CRH &= ~(0xF << 8);     
 GPIOA->CRH |=  (0x4 << 8);     

 GPIOA->CRH &= ~(0xF << 4);
 GPIOA->CRH |= (11 << 4);
	
//
	
 USART1->BRR = 0X1D4C;
 USART1->CR1 |= (1 << 13) | (1 << 3);



while (1){
 sendstring("hello trankhanhnguyen\r\n");
for(int i=0; i < 10000; i++);
}


	
	
};