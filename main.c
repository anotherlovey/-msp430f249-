#include <MSP430x24x.h>
#define uchar unsigned char
#define uint unsigned int
#define CPU_F ((double)1000000) //  CPU 频率 1MHZ
#define delay_ms(x)  __delay_cycles((long)(CPU_F*(double)x/1000.0))  // 延时 x 毫秒

uint ms10; // 10ms 计数器
signed char sec; // 秒计数器
char	Time1;
char	Time2;
 uchar scandata[16] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,
                        0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71};//共阴极数码管0-F 段码

//定义12个LED 灯，对立方向的灯为一组，点亮情况保持一致
  #define  EW_R_0 P2OUT&=~BIT0  // 东方向红灯
  #define  EW_G_0 P2OUT&=~BIT1  // 东方向绿灯
#define  EW_Y_0 P2OUT&=~BIT2  // 东方向黄灯

#define  EW_R_1 P2OUT|=BIT0 //西方向红灯
#define  EW_G_1 P2OUT|=BIT1 //西方向绿灯
#define  EW_Y_1 P2OUT|=BIT2 //西方向黄灯

#define  SN_R_0 P2OUT&=~BIT3 // 南方向红灯
#define  SN_G_0 P2OUT&=~BIT4 // 南方向绿灯
#define  SN_Y_0 P2OUT&=~BIT5 // 南方向黄灯

#define  SN_R_1 P2OUT|=BIT3 //北方向红灯
#define  SN_G_1 P2OUT|=BIT4 //北方向绿灯
#define  SN_Y_1 P2OUT|=BIT5 //北方向黄灯

 void timeint()// 定时器初始化
 {
    CCTL0 = CCIE; // 使能CCR0 中断
    TACTL=TASSEL_2+TAIE+ID_0+MC_2;//设置时钟源和计数模式  ID0时钟不分频=1MHZ  MC模式 =0停止 
    TAR=65536-1000;// 初始计数值 1000US
 }
								 
void  showtime()//显示数据
{
       P4OUT=scandata[Time1/10];//装入秒10位
       
       P5OUT&=~BIT0;//关闭第一位位选   下同依次扫描4位 数码就显示出来了
       delay_ms(5);//延时 动态扫描
       P5OUT|=BIT0;//开通第一位高电平，红灯
       
       P4OUT=scandata[Time1%10];
       P5OUT&=~BIT1; /
       delay_ms(5);
       P5OUT|=BIT1;//绿灯
       
        P4OUT=scandata[Time2/10];//装入秒10位
       
       P5OUT&=~BIT2;//关闭第一位位选   下同依次扫描4位 数码就显示出来了
       delay_ms(5);//延时 动态扫描
       P5OUT|=BIT2;//开通第一位高电平，黄灯
       
       P4OUT=scandata[Time2%10];
       P5OUT&=~BIT3;
       delay_ms(5);
       P5OUT|=BIT3;   //开通第三位高电平，黄灯
}

void main(void)
{  
     delay_ms(3.5);
    WDTCTL = WDTPW + WDTHOLD;    //关闭看门狗        
    
    P4DIR=0xff;            // P4设置方向 输出模式
    P4SEL=0;              // 设置为普通I/O 口
    
    P5DIR=0xff;            // P4设置方向 输出模式
    P5SEL=0;              // 设置为普通I/O 口

    P2DIR=0xff;            // P4设置方向 输出模式
    P2SEL=0;              // 设置为普通I/O 口

    timeint(); //定时器初始化
   _BIS_SR(GIE);//开启总中断
       
  while(1)
  {
    //南北绿灯时，东西红灯（30S）   
    SN_R_1; 
    SN_G_0;  
    SN_Y_1; 
   
    EW_R_0; 
    EW_G_1;  
    EW_Y_1; 
    Time1=20;	//红灯时间
    Time2=25;	//东西红灯时间
    while(Time2>5)
    {
     showtime();//显数 
    }
    SN_G_1; //南北绿灯灭
   
    Time1=Time2;	//5秒黄灯
    while(Time2>0)
    {
     showtime();//显示数据 
     if(ms10<50)//50ms 切换一次
      SN_Y_0; 
    else
      SN_Y_1;   
    }
   
  //南北红灯，东西绿灯（30S），初始显示数字和上面的反过来，且南北黄灯和东西黄灯时间相同； 
   
   SN_R_0; 
   SN_G_1;  
   SN_Y_1; 
   
   EW_R_1; 
   EW_G_0;  
   EW_Y_1; 
   Time1=25;	//红灯时间
   Time2=20;	//红灯时间
   while(Time1>5)
   {
    showtime();//显示数据 
   }
   EW_G_1; //南北绿灯灭 
   
   //sec=3;//3秒黄灯
   Time2=Time1;
   while(Time1>0)
   {
   
    showtime();//显示数据 
    if(ms10<50)//50ms
      EW_Y_0; 
    else
      EW_Y_1;   
   }

 }   
}





#pragma vector=TIMERA0_VECTOR //定时器A 中断服务程序
__interrupt void Timer_0(void) 
{ 

   switch(TAIV)    //TAIV 表示中断向量号  
  { 
    case 10:              //TAIV=10 表示中断计数器溢出中断  
    TAR=65536-10000;// (65536-1000) 10000*10MS 是10秒
    ms10++;
    if(ms10>=100)//100*10=1s
    {
     ms10=0;//100*10MS 是1秒
     sec--;
     Time1--;
    Time2--;   
   }
   break;
  } 
 }