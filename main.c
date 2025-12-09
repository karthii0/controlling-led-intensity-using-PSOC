#include "user_cfg.h"

/* Timer period */
#define TIMER_PERIOD   1000U

void clock_config();

void init_peri_Clock_Config();

int main()
{  
    /* HF CLOCK divider init*/
    Cy_SysClk_ClkHfSetDivider(0u); //0 - No Divider, 1 - DIV by 2, 2 = DIV by 4, 3 = DIV by 8
    clock_config();

    /*GPIO pin init*/
    *((uint32_t *)0x40040200) = (1 << 2); // Set default output value of P2.2 to 1 GPIO_PRT1_DR
    *((uint32_t *)0x40040208) = (6 << 6); // Set drive mode of P1.2 to Digital OP Push Pull GPIO_PRT1_PC
    *((uint32_t *)0x40020200) = (8 << 8); // Assign GPIO to PWM output by selecting the MUX in HSIOM_PORT_SEL1 Register

    *((uint32_t *)0x40040600) = (1 << 2); // Set default output value of P2.2 to 1 GPIO_PRT1_DR
    *((uint32_t *)0x40040608) = (6 << 6); // Set drive mode of P1.2 to Digital OP Push Pull GPIO_PRT1_PC
    *((uint32_t *)0x40020600) = (8 << 8); // Assign GPIO to PWM output by selecting the MUX in HSIOM_PORT_SEL1 Register


    /* Peripheral clock initializatio*/
    init_peri_Clock_Config();

    /*TIMER 5 - PWM - INIT*/
    
    *((uint32_t *)0x40200000) &= ~(1<< 3); //Disable Timer 5  in TCPWM_CTRL Register

    *((uint32_t *)0x40200248) = 0; //Clear the counter register of  TCPWM5 TCPWM_CNT5_COUNTER Register

    *((uint32_t *)0x40200268) = 0x31 ; //Setting Line out behaviour in CC_MATCH_MODE and OVERFLOW_MODE in  TCPWM5 TCPWM_CNT5_TR_CTRL2 Register

    *((uint32_t *)0x40200254)  = (TIMER_PERIOD-1); //Set the Period Register of TCPWM5 TCPWM_CNT5_PERIOD Register

    *((uint32_t *)0x4020024C) =  (300-1) ; //Compare register TCPWM5, TCPWM_CNT5_CC Regsiter 

    *((uint32_t *)0x40200240) |= (4 << 24) | (1 << 3); //Mode (PWM Mode) configuration,Continuous mode by default Bit position 18, and PWM_STOP_ON_KILL of for TCPWM5, TCPWM_CNT5_CTRL Regsiter 
    
    *((uint32_t *)0x40200000) |=  (1<< 5); //Enable Timer 5  in TCPWM_CTRL Register

	*((uint32_t *)0x40200008) |= (1 << 13); //Reload trigger in TCPWM_CMD Register

    enable_irq();
    for(;;)
    {
        
    }

    return 0;
}
/*Peripheral clock initilizations*/
void init_peri_Clock_Config()
{
    //TIMER 5 PWM- CLOCK
    *((uint32_t *)0x40010000) = (1<<30)|(1<<6)|(5<<0); // Disable the Divider 5 using PERI_DIV_CMD 

    *((uint32_t *)0x40010314) = (240 - 1) << 8 ; //Set the divider value in PERI_DIV_16_CTL0, We are configuring Divider 5

    *((uint32_t *)0x40010000) |= (1<<31) |(3<<14) |(63<<8) |(1<<6)|(5<<0); //PERI_DIV_CMD 
    //Enable the divder 31:bit, Keep 3 at 15:14 and 63 13:8 this selects the HFCLK as reference , Select 16 bit divider 7:6, and Select the divider number 5 using 5:0

    *((uint32_t *)0x4001012C) = (1<<6)|(5<<0); // Specify Divider type 7:6 and Selected Divider 3:0 (Divider 5) in register PERI_PCLK_CTL11 TCPWM5 is PERIPHERAL 11

}
void clock_config()
{
    *((uint32_t *)0x40030F08) |=(0<<0);
    *((uint32_t *)0x40030030) = (1<<31);
    *((uint32_t *)0x40030028) |= (0<<0) | (0<<2);  
}