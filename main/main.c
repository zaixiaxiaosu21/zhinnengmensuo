#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "portmacro.h"
#include "stdio.h"
#include "nvs_flash.h"

#include "dri/utils.h"
#include "dri/keyboard.h"
#include "dri/motor.h"
#include "dri/audio.h"
#include "dri/led.h"
#include  "dri/password.h"
#include "dri/finger.h"
#include "dri/bt.h"
#include "dri/wifi.h"
#include "dri/sntp.h"
#include "dri/ota.h"
//初始密码
uint8_t pwd_buffer[6] = {1, 2, 3, 4, 5, 6}; 
//比对密码数组
uint8_t pwd_buffer2[6]={0};
//比对密码数组长度
uint8_t size=0;
//指纹模块上有无手指
uint8_t finger_is_on=0;
//密码比对后指纹模块任务是否就绪
uint8_t finger_enroll_isready=0;
//ota任务是否就绪
uint8_t ota_isready=0;
// 添加按键消抖消息队列
static QueueHandle_t gpio_event_queue = NULL;

//添加中断处理
static void IRAM_ATTR gpio_interrupt_handler(void *arg){

   uint32_t gpio_num = (uint32_t) arg;
   
   if (gpio_num==FINGER_INT)
   { 

      finger_is_on=1;
      //禁用中断防打扰
      gpio_isr_handler_remove(FINGER_INT);
      gpio_isr_handler_remove(KEYBOARD_INT);
   }else
   {
       xQueueSendFromISR(gpio_event_queue, &gpio_num, NULL);
   }
   
   
     
   
   
}
static void process_gpio_interrupt(void *arg)
{
   uint32_t gpio_num;
   while (1)
   {   
      if (xQueueReceive(gpio_event_queue, &gpio_num, portMAX_DELAY)) 
      {
          if (gpio_num==KEYBOARD_INT)
   {
         uint8_t key=KEYBOARD_READ();
         if(key==0xff)//无效值
         {
            continue;
         }
         printf("key: %d\n",key);
         AUDIO_SOUND(11);
         LED_LIGHT(key);
         pwd_buffer2[size++]=key;
         //ota录入任务检测 连续三个按键为m开启ota
         if (size>=3 &&pwd_buffer2[size-1]==11&&pwd_buffer2[size-2]==11&&pwd_buffer2[size-3]==11)
         {
            ota_isready=1;
            memset(pwd_buffer2,0,6);
            size=0;
         }
         
         if (size==6)
         { 
            int32_t pwd=pwd_buffer2[0]*100000+
                        pwd_buffer2[1]*10000+
                        pwd_buffer2[2]*1000+
                        pwd_buffer2[3]*100+
                        pwd_buffer2[4]*10+
                        pwd_buffer2[5]*1;
            printf("pwd:%ld",pwd);
             int32_t password_from_flash =PASSWORD_Get();
             printf("从NVS读取的密码: %ld\n", password_from_flash);
            if (memcmp(pwd_buffer,pwd_buffer2,6)==0)
         {
            finger_enroll_isready=1;
         }
           
            if (pwd==password_from_flash)
         {
            printf("密码输入正确\r\n");
            MOTOR_OpenLock();
            AUDIO_SOUND(25);//开门成功
         }
            if (!PASSWORD_ValidateTempPassword(pwd))
            {
              printf("密码输入正确\r\n");
              MOTOR_OpenLock();
            AUDIO_SOUND(25);//开门成功
            }
              
         
            //PASSWORD_COMPARE(pwd_buffer);
            memset(pwd_buffer2,0,6);
            size=0;
            
         }
          
   }
        
      } 
      DelayMs(20);
   }
   
}
static void reset_finger_module(void) {
     finger_is_on=0;
     finger_enroll_isready=0;
     while (FINGER_Sleep())
     {
      DelayMs(10);
     }
     
   gpio_isr_handler_add(KEYBOARD_INT, gpio_interrupt_handler, (void*)KEYBOARD_INT);
   gpio_isr_handler_add(FINGER_INT,gpio_interrupt_handler,(void*)FINGER_INT);
    
}
static void enroll_finger_task(void *arg) {
   
   while (1)
   {  //当密码比对成功且指纹模块中断触发进入指纹录入流程
      if (finger_is_on&&finger_enroll_isready)
      {
         if (FINGER_Enroll())
         {
            printf("指纹录入失败\r\n");
            AUDIO_SOUND(84);
         }else{
            printf("指纹录入成功\r\n");
            AUDIO_SOUND(83);
         }
         //恢复标志位以及恢复中断状态让指纹芯片重新进入睡眠状态
      reset_finger_module();
      
      }
      
      DelayMs(5000);
   }
   
}
static void identify_finger_task(void *arg){
   while (1)
   {  //当按键录入任务未就绪且手指在指纹模块上
      if (finger_is_on&&!finger_enroll_isready)
      {
          if (FINGER_Identify())
          {
            AUDIO_SOUND(86);
            printf("验证指纹失败\r\n");
          }
          else{
            AUDIO_SOUND(85);
            DelayMs(1000);
            printf("验证指纹成功，开锁 \r\n");
            MOTOR_OpenLock();
            
          }
          reset_finger_module();
      }
     DelayMs(1000);
   }
   
}
static void ota_task(void *arg){
   while (1)
   {
      if (ota_isready==1)
      {
        ota_isready=0;
        OTA_Start();
      }
      DelayMs(10000);
   }
   
}
void app_main()
{   
   // 初始化nvs
  esp_err_t ret;

  // Initialize NVS.
  ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
      ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);
   KEYBOARD_Init();
   MOTOR_Init();
   AUDIO_Init();
   LED_INIT();
   FINGER_Init();
   BT_Init();
   WIFI_Init();
   SNTP_Init();

    // 创建消息队列
    gpio_event_queue = xQueueCreate(10, sizeof(uint32_t));
    
   // 安装GPIO中断服务
    gpio_install_isr_service(0);
    gpio_isr_handler_add(KEYBOARD_INT, gpio_interrupt_handler, (void*)KEYBOARD_INT);
    gpio_isr_handler_add(FINGER_INT,gpio_interrupt_handler,(void*)FINGER_INT);
  
   
    // 创建键盘中断处理任务
    xTaskCreate(process_gpio_interrupt, "gpio_interrupt_task", 2048, NULL, 10, NULL);
    //创建指纹录入任务
     xTaskCreate(enroll_finger_task, "enroll_finger_task", 2048, NULL, 10, NULL);
    //创建指纹识别任务
    xTaskCreate(identify_finger_task, "identify_finger_task", 2048, NULL, 10, NULL);
    //创建OTA升级任务
    xTaskCreate(ota_task, "ota_task", 8192, NULL, 10, NULL);
}