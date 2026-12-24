// Vector v1.0 bench test only. Reset clock HSI16. FDCAN stays in internal loopback.
#include "stm32g4xx_hal.h"
#include <stddef.h>
void __libc_init_array(void) {}
void *memset(void *s, int c, size_t n){ unsigned char *p=s; while(n--) *p++=(unsigned char)c; return s; }
void *memcpy(void *s,const void *d,size_t n){unsigned char *p=s; const unsigned char *a=d; while(n--)*p++=*a++; return s;}
void SysTick_Handler(void){HAL_IncTick();}
static UART_HandleTypeDef uart;
static SPI_HandleTypeDef spi;
static FDCAN_HandleTypeDef bus;
volatile uint8_t whoami, checkpoint;
static void print(const char *s){while(*s) HAL_UART_Transmit(&uart,(uint8_t*)s++,1,30);}
static void pin(GPIO_TypeDef *port, uint16_t mask, uint32_t mode, uint32_t af){
  GPIO_InitTypeDef cfg={.Pin=mask,.Mode=mode,.Pull=GPIO_NOPULL,.Speed=GPIO_SPEED_FREQ_MEDIUM,.Alternate=af};
  HAL_GPIO_Init(port,&cfg);
}
static int sensor(void){
  __HAL_RCC_SPI1_CLK_ENABLE();
  pin(GPIOA,GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7,GPIO_MODE_AF_PP,GPIO_AF5_SPI1);
  spi.Instance=SPI1;
  spi.Init=(SPI_InitTypeDef){.Mode=SPI_MODE_MASTER,.Direction=SPI_DIRECTION_2LINES,.DataSize=SPI_DATASIZE_8BIT,
    .CLKPolarity=SPI_POLARITY_LOW,.CLKPhase=SPI_PHASE_1EDGE,.NSS=SPI_NSS_SOFT,.BaudRatePrescaler=SPI_BAUDRATEPRESCALER_16,
    .FirstBit=SPI_FIRSTBIT_MSB,.TIMode=SPI_TIMODE_DISABLE,.CRCCalculation=SPI_CRCCALCULATION_DISABLE,.CRCPolynomial=7};
  if(HAL_SPI_Init(&spi)!=HAL_OK) return 0;
  uint8_t tx[2]={0x75|0x80,0x00}, rx[2]={0};
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
  HAL_StatusTypeDef st=HAL_SPI_TransmitReceive(&spi,tx,rx,2,20);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
  whoami=rx[1];
  return st==HAL_OK && whoami==0x47;
}
static int internal_loop(void){
  __HAL_RCC_FDCAN_CONFIG(RCC_FDCANCLKSOURCE_PCLK1);
  __HAL_RCC_FDCAN_CLK_ENABLE();
  bus.Instance=FDCAN1;
  bus.Init=(FDCAN_InitTypeDef){.ClockDivider=FDCAN_CLOCK_DIV1,.FrameFormat=FDCAN_FRAME_CLASSIC,
   .Mode=FDCAN_MODE_INTERNAL_LOOPBACK,.NominalPrescaler=2,.NominalSyncJumpWidth=1,.NominalTimeSeg1=13,.NominalTimeSeg2=2,
   .DataPrescaler=2,.DataSyncJumpWidth=1,.DataTimeSeg1=13,.DataTimeSeg2=2,
   .StdFiltersNbr=1,.ExtFiltersNbr=0,.TxFifoQueueMode=FDCAN_TX_FIFO_OPERATION};
  FDCAN_FilterTypeDef f={.IdType=FDCAN_STANDARD_ID,.FilterIndex=0,.FilterType=FDCAN_FILTER_MASK,
   .FilterConfig=FDCAN_FILTER_TO_RXFIFO0,.FilterID1=0x123,.FilterID2=0x7FF};
  FDCAN_TxHeaderTypeDef hdr={.Identifier=0x123,.IdType=FDCAN_STANDARD_ID,.TxFrameType=FDCAN_DATA_FRAME,
   .DataLength=FDCAN_DLC_BYTES_2,.FDFormat=FDCAN_CLASSIC_CAN,.BitRateSwitch=FDCAN_BRS_OFF};
  if(HAL_FDCAN_Init(&bus)!=HAL_OK||HAL_FDCAN_ConfigFilter(&bus,&f)!=HAL_OK||
     HAL_FDCAN_ConfigGlobalFilter(&bus,FDCAN_REJECT,FDCAN_REJECT,FDCAN_REJECT_REMOTE,FDCAN_REJECT_REMOTE)!=HAL_OK||
     HAL_FDCAN_Start(&bus)!=HAL_OK)return 0;
  uint8_t tx[8]={0xA5,0x5A},rx[8]={0};FDCAN_RxHeaderTypeDef got;
  if(HAL_FDCAN_AddMessageToTxFifoQ(&bus,&hdr,tx)!=HAL_OK)return 0;
  uint32_t t=HAL_GetTick();
  while(!HAL_FDCAN_GetRxFifoFillLevel(&bus,FDCAN_RX_FIFO0))if(HAL_GetTick()-t>=50)return 0;
  return HAL_FDCAN_GetRxMessage(&bus,FDCAN_RX_FIFO0,&got,rx)==HAL_OK&&got.Identifier==0x123&&
    got.DataLength==FDCAN_DLC_BYTES_2&&rx[0]==0xA5&&rx[1]==0x5A;
}
int main(void){
  HAL_Init();__HAL_RCC_GPIOA_CLK_ENABLE();__HAL_RCC_GPIOB_CLK_ENABLE();
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
  pin(GPIOA,GPIO_PIN_4,GPIO_MODE_OUTPUT_PP,0);
  pin(GPIOB,GPIO_PIN_3,GPIO_MODE_OUTPUT_PP,0);checkpoint=1;
  for(int i=0;i<6;++i){HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_3);HAL_Delay(500);}
  __HAL_RCC_USART2_CLK_ENABLE();pin(GPIOA,GPIO_PIN_2|GPIO_PIN_3,GPIO_MODE_AF_PP,GPIO_AF7_USART2);
  uart.Instance=USART2;
  uart.Init=(UART_InitTypeDef){.BaudRate=115200,.WordLength=UART_WORDLENGTH_8B,.StopBits=UART_STOPBITS_1,
   .Parity=UART_PARITY_NONE,.Mode=UART_MODE_TX_RX,.OverSampling=UART_OVERSAMPLING_16};
  if(HAL_UART_Init(&uart)!=HAL_OK)while(1){}
  checkpoint=2; print("Vector: echo test 5s\r\n");
  uint8_t x;uint32_t t=HAL_GetTick();
  while(HAL_GetTick()-t<5000)if(HAL_UART_Receive(&uart,&x,1,40)==HAL_OK)HAL_UART_Transmit(&uart,&x,1,40);
  checkpoint=3;print(sensor()?"\r\nIMU ID 47 OK\r\n":"\r\nIMU FAIL\r\n");
  checkpoint=4;print(internal_loop()?"LOOP OK\r\n":"LOOP FAIL\r\n");
  checkpoint=5;
  while(1){HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_3);HAL_Delay(500);
    if(HAL_UART_Receive(&uart,&x,1,10)==HAL_OK)HAL_UART_Transmit(&uart,&x,1,40);}
}
