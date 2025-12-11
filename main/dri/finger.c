#include "finger.h"
void FINGER_GetChipSN(void);
uint8_t FINGER_ValidTemplateNum(void);
void FINGER_SetSecurityLevelToZero(void);
uint8_t FINGER_GetImage(void);
uint8_t FINGER_GenChar(uint8_t BufferID);
uint8_t FINGER_RegModel(void);
uint8_t FINGER_storeChar(uint8_t PageID);
 uint8_t FINGER_Search(void);
void FINGER_Init(){
    uart_config_t uart_conf={
        .baud_rate=57600,
        .data_bits=UART_DATA_8_BITS,
        .flow_ctrl=UART_HW_FLOWCTRL_DISABLE,
        .stop_bits=UART_STOP_BITS_1,
        .parity=UART_PARITY_DISABLE,
        .source_clk=UART_SCLK_DEFAULT,
    };
    //uart配置
    uart_driver_install(UART_NUM_1,2048,0,0,NULL,0);
    uart_param_config(UART_NUM_1,&uart_conf);
    //路由分配tx和rx引脚
    uart_set_pin(UART_NUM_1,21,20,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE);

    //配置中断引脚
    gpio_config_t io_conf={
        .mode=GPIO_MODE_INPUT,
        .intr_type=GPIO_INTR_POSEDGE,//上升沿
        .pin_bit_mask=(1ULL<<10),
    };
    gpio_config(&io_conf);
    //启动时间
    DelayMs(150);
    FINGER_GetChipSN();
    FINGER_ValidTemplateNum();
    FINGER_SetSecurityLevelToZero();
    while (FINGER_Sleep())
    {
        DelayMs(10);
    }
   
    

}
void FINGER_GetChipSN(void){
    uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[13]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X04,
       0X34,
       0X00,
       0X00,0X39,
    };
    uart_write_bytes(UART_NUM_1,cmd,13);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,100/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
     {
        printf("获取SN成功 %.32s\r\n",&recv_buff[10]);
        return;
     }else{
        printf("获取SN失败\r\n");
     }
     
   }
   

}
uint8_t FINGER_ValidTemplateNum(void){
    uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[12]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X03,
       0X1d,
       0X00,0X21,
    };
    uart_write_bytes(UART_NUM_1,cmd,12);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,100/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
     {
        printf("有效模板个数： %d\r\n",recv_buff[11]);
        return recv_buff[11];
     }else{
        printf("获取有效模板个数失败\r\n");
     }
     
   }
   return 0xff;
}
uint8_t FINGER_Sleep(void){
     uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[12]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X03,
       0X33,
       0X00,0X37,
    };
    uart_write_bytes(UART_NUM_1,cmd,12);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,100/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
     {
        printf("休眠成功\r\n");
        return 0;
     }else{
        printf("休眠失败\r\n");
        return 1;
     }
     
   }
   return 1;
}
void FINGER_SetSecurityLevelToZero(void){
      uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[14]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X05,
       0X0E,
       0X07,
       0X00,
       0X00,0X00,
    };
    uint16_t checksum=cmd[6]+cmd[7]+cmd[8]+cmd[9]+cmd[10]
    +cmd[11];
    cmd[12]=checksum>>8;
    cmd[13]=checksum;
    uart_write_bytes(UART_NUM_1,cmd,14);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,100/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
        {
        printf("设置安全等级成功\r\n");
        return ;
     }else{
        printf("设置安全等级失败\r\n");
     }
     
     
     
   }
   
}
uint8_t FINGER_GetImage(void){
      uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[12]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X03,
       0X01,
       0X00,0X05,
    };
    uart_write_bytes(UART_NUM_1,cmd,12);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,100/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
     {
        printf("获取图像成功\r\n");
        return 0;
     }else if(recv_buff[9]==0x01){
        printf("收包有误\r\n");
        return 1;
     }else{
        printf("传感器上无手指\r\n");
        return 1;
     }
     
   }
   return 1;
}
uint8_t FINGER_GenChar(uint8_t BufferID){
        uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[13]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X04,
       0X02,
       0X00,
       0X00,0X00,
    };
    cmd[10]=BufferID;
    uint16_t checksum=cmd[6]+cmd[7]+cmd[8]+cmd[9]+cmd[10];
    cmd[11]=checksum>>8;
    cmd[12]=checksum;
    uart_write_bytes(UART_NUM_1,cmd,13);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,500/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
        {
        printf("生成特征码成功\r\n");
        return 0 ;
     }else{
        printf("生成特征码失败\r\n");
        return 1;
     }
     
     
     
   }
   return 1;
}
uint8_t FINGER_RegModel(void){

        uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[12]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X03,
       0X05,
       0X00,0X09,
    };
   
    uart_write_bytes(UART_NUM_1,cmd,12);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,500/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
        {
        printf("合并成功\r\n");
        return 0 ;
     }else{
        printf("合并失败\r\n");
        return 1;
     }
     
     
     
   }
   return 1;
}
uint8_t FINGER_storeChar(uint8_t PageID){
         uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[15]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X06,
       0X06,
       0X01,
       0x00,0x00,
       0X00,0X00,
    };
    cmd[11]=0x00;
    cmd[12]=PageID;
    uint16_t checksum=cmd[6]+cmd[7]+cmd[8]+cmd[9]+cmd[10]+cmd[11]+cmd[12];
    cmd[13]=checksum>>8;
    cmd[14]=checksum;
    uart_write_bytes(UART_NUM_1,cmd,15);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,500/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
        {
        printf("储存成功\r\n");
        return 0 ;
     }else{
        printf("储存失败\r\n");
        return 1;
     }
     
     
     
   }
   return 1;
}
 uint8_t FINGER_Search(void){
          uint8_t recv_buff[64];
    int recv_buff_len=0;
    uint8_t cmd[17]={
       0XEF,0X01,
       0XFF,0XFF,0XFF,0XFF,
       0X01,
       0X00,0X08,
       0X04,
       0X01,
       0x00,0x00,
       0xFF,0XFF,
       0X00,0X00,
    };
    
    uint16_t checksum=cmd[6]+cmd[7]+cmd[8]+cmd[9]+cmd[10]+cmd[11]+cmd[12]+cmd[13]+cmd[14];
    cmd[15]=checksum>>8;
    cmd[16]=checksum;
    uart_write_bytes(UART_NUM_1,cmd,17);
   recv_buff_len= uart_read_bytes(UART_NUM_1,recv_buff,64,500/portTICK_PERIOD_MS);
   if (recv_buff_len)
   {
     if (recv_buff[9]==0x00)
        {
        printf("搜索成功\r\n");
        return 0 ;
     }else{
        printf("搜索失败\r\n");
        return 1;
     }
     
     
     
   }
   return 1;
 }
uint8_t FINGER_Enroll(void){
    int n=1;
    SendGetImageCmd:
    if (FINGER_GetImage()) goto SendGetImageCmd;
    if (FINGER_GenChar(n))  goto SendGetImageCmd;
    if (n>=4)
    {
        if (FINGER_RegModel()) goto Error;

        uint8_t count=FINGER_ValidTemplateNum();

        if (FINGER_storeChar(1)) goto Error;
        
        FINGER_ValidTemplateNum();
        return 0;
        
    }else{
      n++;
      AUDIO_SOUND(82);
       DelayMs(2000);
       AUDIO_SOUND(81);
      goto SendGetImageCmd;
       
    }
    
    Error: 
    return 1;
    
}
uint8_t FINGER_Identify(void){
   if (FINGER_GetImage()) return 1;
   if (FINGER_GenChar(1))  return 1;
   if (FINGER_Search())  return 1;
   return 0;
}