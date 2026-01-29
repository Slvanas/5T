#include "stc15f2k60s2.h"
#include "init.h"
#include "leds.h"
#include "timer.h"
#include "key.h"
#include "Exint.h"
#include "eep.h"
#include "Uart.h"
#include "Qudong.h"
#include "Veiw.h"
#include "Ws.h"

//#define 0    0 
extern unsigned char  leds_buffer[6] ;
extern unsigned char xdata ppvv;
extern unsigned char data th[28];
extern unsigned char key[4];

 unsigned int xdata outtttt=0;

void main()
{
	LEDS_Init();	//设置推挽
	TIM0_Init();	//定时器
	ExintInit();
	EA=1;
	eepread(th,28);
	UartInit(); 
	if(TorNULL==0)
	{
		 leds_buffer[0]=18;
		 leds_buffer[1]=18;
		 leds_buffer[2]=18;
		 leds_buffer[3]=18;
		 leds_buffer[4]=18;
		 leds_buffer[5]=18;
	 }
//	 else
//	 {
//		 leds_buffer[0]=28;
//		 leds_buffer[1]=28;
//		 leds_buffer[2]=28;
//		 leds_buffer[3]=28;
//		 leds_buffer[4]=28;
//		 leds_buffer[5]=28;	
//	 }
	delay_ms(1500);
	delay_ms(500);
	key[0]=0;
	key[1]=0;
	key[2]=0;
	key[3]=0;
	outtttt=3300;
   	ppvv=0;
	while(1)
	{
		if(ppvv==0)
		{  
			wsdup();
		}		 
         temperature_recording_process();      //新增功能
		 keyonview();
		 wsdcl();	   		 			
	}
}

