#include "time.h"
#include <inttypes.h>
#include <stdio.h>
int32_t hash_code(char *s) {
  int32_t h = 0;
  int i = 0;
  while (i < 19 + 8) {
    h = (h << 5) - h + ((uint8_t)s[i] | 0);
    i++;
  }
  return h;
}
int main(){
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
   
       sprintf(time_buff, "%" PRIu64,  now_in_miuntes);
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
    int32_t temp_password=(code%100000+100000)%100000;
      printf("trmp:timebuff:%s",time_buff);
    printf("trmp:password:%ld",temp_password);
   
}