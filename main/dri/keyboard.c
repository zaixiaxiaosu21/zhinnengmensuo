#include "keyboard.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "utils.h"
#include <stdint.h>

#define IIC_SDA 2
#define IIC_SCL 1

#define IIC_SDA_SEL (1ULL << IIC_SDA)
#define IIC_SCL_SEL (1ULL << IIC_SCL)

#define IIC_SDA_OUT gpio_set_direction(IIC_SDA, GPIO_MODE_OUTPUT)
#define IIC_SDA_IN gpio_set_direction(IIC_SDA, GPIO_MODE_INPUT)

#define IIC_SDA_HIGH gpio_set_level(IIC_SDA, 1)
#define IIC_SDA_LOW gpio_set_level(IIC_SDA, 0)

#define IIC_SDA_READ gpio_get_level(IIC_SDA)

#define IIC_SCL_HIGH gpio_set_level(IIC_SCL, 1)
#define IIC_SCL_LOW gpio_set_level(IIC_SCL, 0)
void KEYBOARD_Init(void){
    gpio_config_t io_conf={};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = IIC_SDA_SEL | IIC_SCL_SEL;
    gpio_config(&io_conf);
    
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.intr_type=GPIO_INTR_POSEDGE;//上升沿触发
    io_conf.pin_bit_mask = 1ULL << KEYBOARD_INT;
    gpio_config(&io_conf);
    DelayMs(300);//唤醒事件
    
}
void IIC_Start(void){
     IIC_SDA_OUT;
     IIC_SDA_HIGH;
     IIC_SCL_HIGH;
     DelayMs(1);
     IIC_SDA_LOW;
     DelayMs(1);
     IIC_SCL_LOW;
     DelayMs(1);

}
//发送一个字节数据，并获得应答
uint8_t IIC_SendByteAndGetNACK(uint8_t byte){ 
    uint8_t i;
    IIC_SDA_OUT;
    for (uint8_t i = 0; i < 8; i++)
    {
       IIC_SCL_LOW;
       DelayMs(1);
       if ((byte>>7)&0x01)
       {
         IIC_SDA_HIGH;
       }
       else
       {
         IIC_SDA_LOW;
       }
       DelayMs(1);
       IIC_SCL_HIGH;
       DelayMs(1);
       byte<<=1;
       
    }
    IIC_SCL_LOW;
    DelayMs(3);
    IIC_SDA_IN;
    DelayMs(3);
    IIC_SCL_HIGH;
    DelayMs (1);
    i=250;
    while (i--)
    {   
       if (!IIC_SDA_READ)
       {
        IIC_SCL_LOW;
        return 0;
       }
       
    }
    IIC_SCL_LOW;
       return 1;
    
    
}
void IIC_Respond(uint8_t ACKSignal){
   IIC_SDA_OUT;
   IIC_SDA_LOW;
   IIC_SCL_LOW;
   if (ACKSignal)
   {
      IIC_SDA_HIGH;
   }else
   {
      IIC_SDA_LOW;
   }
   DelayMs(1);
   IIC_SCL_HIGH;
   DelayMs(1);
   IIC_SCL_LOW;
}
void IIC_Stop(){
   IIC_SCL_LOW;
   IIC_SDA_OUT;
   IIC_SDA_LOW;
   DelayMs(1);
   IIC_SCL_HIGH;
   DelayMs(1);
   IIC_SDA_HIGH;
}
uint8_t IIC_ReceiveByte(void){
   uint8_t i=0;
   uint8_t buffer=0;
   IIC_SDA_IN;
   IIC_SCL_LOW;
   for (i = 0; i < 8; i++)
   {
      DelayMs(1);
      IIC_SCL_HIGH;
      buffer=(buffer<<1)|IIC_SDA_READ;
      DelayMs(1);
      IIC_SCL_LOW;
}   
   return buffer;   
}
uint8_t IIC_Simple_Read(uint16_t *result){
   uint8_t buffer1=0;
   uint8_t buffer2=0;
   IIC_Start();
   if(IIC_SendByteAndGetNACK((0x42<<1)|0x01)){
      IIC_Stop();
      return 1;//失败
   }
   buffer1=IIC_ReceiveByte();
   IIC_Respond(0);
   buffer2=IIC_ReceiveByte();
   IIC_Respond(1);
   IIC_Stop();
   *result=((uint16_t )buffer1<<8)|buffer2;
   return 0;
}
uint8_t KEYBOARD_READ(void){
   uint16_t result=0xff;//无效值
   IIC_Simple_Read(&result);
   if (result == 0x8000)
    return 0;
  if (result == 0x4000)
    return 1;
  if (result == 0x2000)
    return 2;
  if (result == 0x1000)
    return 3;
  if (result == 0x0100)
    return 4;
  if (result == 0x0400)
    return 5;
  if (result == 0x0200)
    return 6;
  if (result == 0x0800)
    return 7;
  if (result == 0x0040)
    return 8;
  if (result == 0x0020)
    return 9;
  if (result == 0x0010)
    return 10; // `#`
  if (result == 0x0080)
    return 11; // `M`
  // printf("result:%x\n",result);
  return 0xFF;
}
