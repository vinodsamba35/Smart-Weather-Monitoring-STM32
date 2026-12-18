//**********************rayanmini pins**************
#define RED_LED 13
#define GREEN_LED 14
#define BUSSER 12
#define SW_UP 8
#define SW_DOWN 9
#define SW_ENT 10

//*******************************GPIO_PORTS*****************
#define GPIOA 0
#define GPIOB 1
#define GPIOC 2

//*******************************MODES**************************
#define IN 0
#define OUT 1
#define ALT 2
#define ANL 3
//*******************************DATA****************************
#define SET 1
#define RESET 0

#define PULL_UP 5
#define PULL_DOWN 6

//*********************************GPIO_FUNCTION_DEFINATIONS*****************
void KM_GPIO_Init(int port);
void KM_GPIO_Pin_Mode(int port,int pin,int mode);
void KM_GPIO_Write_Pin(int port,int pin,int data);
void KM_GPIO_Toggle(int port,int pin);
int KM_GPIO_Read_Pin(int port,int pin);