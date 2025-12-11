#include "password.h"
#include "nvs.h"
#include "time.h"
#include <inttypes.h>

/**
 * @brief 设置密码
 * 
 */
void PASSWORD_Set(int32_t password){
    nvs_handle_t myhandle;
    nvs_open("smartlock",NVS_READWRITE,&myhandle);
    nvs_set_i32(myhandle,"password",password);
    nvs_commit(myhandle);
    nvs_close(myhandle);
}
  

/**
 * @brief 获取密码
 * 
 */
int32_t PASSWORD_Get(void){
    nvs_handle_t myhandle;
    nvs_open("smartlock",NVS_READWRITE,&myhandle);
    int32_t password;
    nvs_get_i32(myhandle,"password",&password);
    nvs_close(myhandle);
    return password;

  
}
/**
 * @brief 临时密码哈希函数
 * 
 */
int32_t hash_code(char *s) {
  int32_t h = 0;
  int i = 0;
  while (i < 19 + 8) {
    h = (h << 5) - h + ((uint8_t)s[i] | 0);
    i++;
  }
  return h;
}
/**
 * @brief 生成临时密码并验证
 * 
 */
uint8_t PASSWORD_ValidateTempPassword(int32_t  temp){
    //获取时间戳
    time_t now;
    now=time(&now);
     printf("当前时间(以秒为单位):%" PRIu64 "\n", now);
    uint64_t now_in_miuntes=now/60;
     printf("当前时间(以分钟为单位):%" PRIu64 "\n", now_in_miuntes);
    //根据20分钟内时间戳和19位字符串生成哈希码
    char* lockstr="Stefanie_smart_lock" ;
     char time_buff[21]={0};
     char key[27]={0};
    for (int k = 0; k < 20; k++)
    {
       sprintf(time_buff, "%" PRIu64,  now_in_miuntes-k);
    printf("%s\r\n",time_buff);
    
    for (uint8_t i = 0; i < 19; i++)
    {
        key[i]=lockstr[i];
    }
    for (uint8_t j = 19; j< 27; j++)
    {
        key[j]=time_buff[j-19];
    }
    int32_t code=hash_code(key);
    //取六位数
    int32_t temp_password=(code%1000000+1000000)%1000000;
    printf("前[%d]分钟密码为：%ld\r\n",k,temp_password);
    //验证临时密码是否一致
    if (temp==temp_password)
    {   
        
        return 0;
    }
    //return 1; 添加后会只验证一次
    }
    return 1;  
}