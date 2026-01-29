#include "key.h"
#include "Veiw.h"
#include "eep.h"
#include "stc15f2k60s2.h"
#include "adc.h"
#include "qudong.h"
#include "init.h"
#include  "Uart.h"


#define set_page_num	20		//设置页面的页数 最多20页
code unsigned char meum0[]={1,2,3,4,5,6,21,22,7,8,9,10,11,12,24,25,13,14,15,16};

extern unsigned char xdata thhotctrl1;  
extern unsigned char xdata thsdctrl1;
extern unsigned char xdata thhotctrl2;
extern unsigned char xdata thsdctrl2;
extern unsigned char xdata thfatctrl1;
extern unsigned char xdata thfatctrl2;
extern unsigned char xdata thfatctrl1_shi;
extern unsigned char xdata thfatctrl2_shi;
extern unsigned char xdata chaowenctrl1;
extern unsigned char xdata chaowenctrl2;
extern unsigned char  key[4];
extern unsigned int xdata handctrltime;
extern unsigned int xdata showalltime;
extern unsigned char showjj;
unsigned char xdata key_flag=0;

extern unsigned char data th[28];
extern unsigned char xdata ppvv;
extern unsigned char leds_buffer[6];
extern unsigned char xdata thfathandctrl1;
extern unsigned char xdata thfathandctrl2;
extern unsigned char led_status;
 unsigned int xdata muentimeout=0;
 unsigned int xdata shownum=0;
 unsigned char xdata meums=0;
unsigned char ppvvshow1=0;
unsigned char eepctrl=0;
//unsigned char keyon1,keyon2,keyon3,keyon4;

unsigned char keyon_0,keyon_1,keyon_2,keyon_3;
unsigned char showcccc=0;
extern unsigned char  keynum[4];

extern unsigned int xdata wddata;
extern unsigned int xdata pldata;

void SW(void)
{			
	if(key[1]==1)
	{
		handctrltime=1200;
		thhotctrl1=1;
		thsdctrl1=1;	
		thfatctrl1=1;
        thfatctrl1_shi=1;
		thhotctrl2=1;
		thsdctrl2=1;	
		thfatctrl2=1;
        thfatctrl2_shi=1;
	}
	if(key[1]==2)
	{
		handctrltime=0;
		thhotctrl1=0;
		thsdctrl1=0;	
		thfatctrl1=0;
        thfatctrl1_shi=0;
		thhotctrl2=0;
		thsdctrl2=0;	
		thfatctrl2=0;
        thfatctrl2_shi=0;
	}				
}


void keyonview(void)
{
	 if(muentimeout==0)
	 {
		 if(eepctrl==1)
		 {
			 eepctrl=0;
			 eepread(th,28);
			 UartInit();
		 }
		 ppvv=0;
	 }
	if(ppvv==0)
	{
	   	shownum=0;
		showwsd();			 
		if(showalltime<500) 
		{
			led_status|=0x08;		//两路灯切换显示
			led_status&=0xEF;
		}
		else
		{
			led_status&=0xF7;
			led_status|=0x10;
		}		
	   
		if(key[0]==1)		
			key[0]=0;			
		else if(key[0]==2)		//长按进入设置caidan 
		{
			if(keyon_0!=2)
			{
				keyon_0=2;
				ppvv=1;
				eepctrl=1;
				showjj=1;				
				meums=0;
				showcccc=0;					
			}				   
		}
		else if(key[0]==0)
		{
			keyon_0=0;
		}
		else{}
			
		if(key[1]==1)
		{	
			SW();				
			key[1]=0;	
		}
		else if(key[1]==2)
		{
			SW();
			key[1]=0;
		}
		if(key[1]==0)
			keyon_1=0;
		
			
		if(key[2]==1)
		{
			key[2]=0;
            key_flag = 1;
			if(showalltime>500)
				showalltime=0;
			else
				showalltime=500;			
		}
		if(key[3]==1)
		{
			key[3]=0;
            key_flag = 1;
			if(showalltime>500)
				showalltime=0;
			else			
				showalltime=500;			
		}	
	}
	else
	{}
		
	if(ppvv==1)
	{
		if(key[0]==1)
		{
			key[0]=0;
			showcccc=0;				
			meums++;			
			if(meums>=set_page_num)
			{
				meums=0;
				ppvv=0;	
				eepwrite(th,28);
                showalltime=0;
                muentimeout=0;
			}
			else
				showjj=meum0[meums];					   
		}
		else
		{}
		
		if(key[1]==1)
		{
			key[1]=0;			
			showcccc=0;
			if(meums==0)
			{
				ppvv=0;	
				eepwrite(th,28);
			}
			else
			{
				meums--;
				showjj=meum0[meums];				
			}
		}
		else
		{}	
			
		if(key[3]==1)
		{		
			key[3]=0;			
			if(showjj == 14)
			{				
				if(th[14]==0)
				{
					th[14] =1;
					TL1=0XE0;
					TH1=0XFE;
				}
				else
				{
					th[14]=0;
					TL1=0XC0;
					TH1=0xFD;
				}
			}
			else
			{
				if(th[showjj]>0)
					th[showjj]--;				
			}
		}
		else
		{}
		
		if(key[2]==1)
		{
			key[2]=0;
						
			if(showjj == 14)
			{
				if(th[14]==0)
				{
					th[14] =1;
					TL1=0XE0;
					TH1=0XFE;
				}
				else
				{
					th[14]=0;
					TL1=0XC0;
					TH1=0xFD;
				}
			}
			else
			{
				th[showjj]++;
			}
		}
		else
		{}
			
		shownum++;
		if(shownum>30)
		{
			shownum=0;
			if(key[3]==2)
			{		
				delay_ms(60);
				if(th[showjj]>0)
					th[showjj]--;								
			}
			if(key[2]==2)
			{
				delay_ms(60);				
				th[showjj]++;									
			}
		}
		showkeyview(showjj);		
	}
}