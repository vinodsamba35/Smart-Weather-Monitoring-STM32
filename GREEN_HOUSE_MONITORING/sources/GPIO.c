#include "STM32F401RBT6.h"
#include "GPIO.h"

 void KM_GPIO_Init(int port)
{
	switch(port)
	{
		case GPIOA:RCC_AHB1ENR|=(1<<GPIOA);
			break;
		case GPIOB:RCC_AHB1ENR|=(1<<GPIOB);
			break;
		case GPIOC:RCC_AHB1ENR|=(1<<GPIOC);
			break;
	}
}



void KM_GPIO_Pin_Mode(int port,int pin,int mode)
{
	switch(port)
	{
		
		//PORT A
		case GPIOA:switch(mode)
		{
			case OUT:
				GPIOA_MODER&=~(0x03<<(pin*2));
				GPIOA_MODER|=(0x01<<pin*2);
				break;
			
			case IN:
				GPIOA_MODER&=~(0x03<<pin*2);
				break;
			
			case ALT:
				GPIOA_MODER&=~(0x03<<pin*2);
				GPIOA_MODER|=(0x02<<pin*2);
				break;
			
			case ANL:
				GPIOA_MODER&=~(0x03<<pin*2);
				GPIOA_MODER|=(0x03<<pin*2);
				break;
			
			case PULL_UP:
				GPIOA_PUPDR&=~(0x03<<pin*2);
				GPIOA_PUPDR|=(0x01<<pin*2);
				break;
			
			case PULL_DOWN:
				GPIOA_PUPDR&=~(0x03<<pin*2);
				GPIOA_PUPDR|=(0x02<<pin*2);
				break;
		}
		break;
		
		//PORT B
		case GPIOB:switch(mode)
		{
			case OUT:
				GPIOB_MODER&=~(0x03<<pin*2);
				GPIOB_MODER|=(0x01<<pin*2);
				break;
			
			case IN:
				GPIOB_MODER&=~(0x03<<pin*2);
				break;
			
			case ALT:
				GPIOB_MODER&=~(0x03<<pin*2);
				GPIOB_MODER|=(0x02<<pin*2);
				break;
			
			case ANL:
				GPIOB_MODER&=~(0x03<<pin*2);
				GPIOB_MODER|=(0x03<<pin*2);
				break;
			
			case PULL_UP:
				GPIOB_PUPDR&=~(0x03<<pin*2);
				GPIOB_PUPDR|=(0x01<<pin*2);
				break;
			
			case PULL_DOWN:
				GPIOB_PUPDR&=~(0x03<<pin*2);
				GPIOB_PUPDR|=(0x02<<pin*2);
				break;
		}
		break;
		
		//PORT C
		case GPIOC:switch(mode)
		{
			case OUT:
				GPIOC_MODER&=~(0x03<<pin*2);
				GPIOC_MODER|=(0x01<<pin*2);
				break;
			
			case IN:
				GPIOC_MODER&=~(0x03<<pin*2);
				break;
			
			case ALT:
				GPIOC_MODER&=~(0x03<<pin*2);
				GPIOC_MODER|=(0x02<<pin*2);
				break;
			
			case ANL:
				GPIOC_MODER&=~(0x03<<pin*2);
				GPIOC_MODER|=(0x03<<pin*2);
				break;
			
			case PULL_UP:
				GPIOC_PUPDR&=~(0x03<<pin*2);
				GPIOC_PUPDR|=(0x01<<pin*2);
				break;
			
			case PULL_DOWN:
				GPIOC_PUPDR&=~(0x03<<pin*2);
				GPIOC_PUPDR|=(0x02<<pin*2);
				break;
		}
	}
}
	

void KM_GPIO_Write_Pin(int port,int pin,int data)
{
	switch(port)
	{
		//PORT A
		case GPIOA:switch(data)
		{
			case SET:
				GPIOA_ODR|=(1<<pin);
				break;
			
			case RESET:
				GPIOA_ODR&=~(1<<pin);
				break;
		}
		break;
			
		//PORT B
		case GPIOB:switch(data)
		{
			case SET:
				GPIOB_ODR|=(1<<pin);
				break;
			
			case RESET:
				GPIOB_ODR&=~(1<<pin);
				break;
		}
		break;
		
		//PORT B
		case GPIOC:switch(data)
		{
			case SET:
				GPIOC_ODR|=(0x1<<pin);
				break;
			
			case RESET:
				GPIOC_ODR&=~(0x1<<pin);
				break;
		}
	}
}


void KM_GPIO_Toggle(int port,int pin)
{
	switch(port)
	{
		case GPIOA:
			GPIOA_ODR ^=(0x1<<pin);
			break;
		
		case GPIOB:
			GPIOB_ODR ^=(0x1<<pin);
			break;
		
		case GPIOC:
			GPIOC_ODR ^=(0x1<<pin);
			break;
	}
}
		

int KM_GPIO_Read_Pin(int port,int pin)
{
	switch(port)
	{
		case GPIOA:
			return GPIOA_IDR &(0x1<<pin);

		
		case GPIOB:
			return GPIOB_IDR &(0x1<<pin);
		
		
		case GPIOC:
			return GPIOC_IDR &(0x1<<pin);
	}
	return 0;
}