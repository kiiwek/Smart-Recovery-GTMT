#include "max6675.h"
#include "em_cmu.h"
#include "em_gpio.h"
#include "em_usart.h"
/* Test only: LCD disabled. USART2 SCK PC02, RX PC01, CS PC03. */
void max6675_init(void){
 CMU_ClockEnable(cmuClock_GPIO,true); CMU_ClockEnable(cmuClock_USART2,true);
 GPIO_PinModeSet(gpioPortC,2,gpioModePushPull,0);
 GPIO_PinModeSet(gpioPortC,1,gpioModeInput,0);
 GPIO_PinModeSet(gpioPortC,3,gpioModePushPull,1);
 USART_InitSync_TypeDef cfg=USART_INITSYNC_DEFAULT;
 cfg.baudrate=500000; cfg.msbf=true; cfg.clockMode=usartClockMode0;
 USART_InitSync(USART2,&cfg);
 GPIO->USARTROUTE[2].CLKROUTE=(gpioPortC<<_GPIO_USART_CLKROUTE_PORT_SHIFT)|(2u<<_GPIO_USART_CLKROUTE_PIN_SHIFT);
 GPIO->USARTROUTE[2].RXROUTE=(gpioPortC<<_GPIO_USART_RXROUTE_PORT_SHIFT)|(1u<<_GPIO_USART_RXROUTE_PIN_SHIFT);
 GPIO->USARTROUTE[2].ROUTEEN=GPIO_USART_ROUTEEN_CLKPEN|GPIO_USART_ROUTEEN_RXPEN;
}
bool max6675_read(uint16_t *q){
 GPIO_PinOutClear(gpioPortC,3);
 uint16_t v=(uint16_t)USART_SpiTransfer(USART2,0)<<8;
 v|=USART_SpiTransfer(USART2,0); GPIO_PinOutSet(gpioPortC,3);
 if(v&0x8006u)return false; *q=(v>>3)&0xfffu; return true;
}
