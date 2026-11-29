#include "max30102.h"
#include "i2c.h"
#define ADDR 0x57
static bool wr(uint8_t r,uint8_t v){return i2c_write_register(ADDR,r,v)==i2cTransferDone;}
static bool rd(uint8_t r,uint8_t *v,unsigned n){return i2c_read_registers(ADDR,r,v,n)==i2cTransferDone;}
bool max30102_init(void){
 uint8_t id=0;
 if(!rd(0xff,&id,1)||id!=0x15) return false;
 return wr(0x09,0x00)&&wr(0x04,0)&&wr(0x05,0)&&wr(0x06,0)&&wr(0x08,0x10)&&wr(0x0a,0x27)&&wr(0x0c,0x24)&&wr(0x0d,0x24)&&wr(0x09,0x03);
}
bool max30102_read(uint32_t *red,uint32_t *ir,bool *fresh){
 uint8_t ptr[3], b[6]; *fresh=false;
 if(!rd(0x04,ptr,3)) return false;
 unsigned n=(ptr[0]-ptr[2])&31u;
 if(ptr[1]&31u){wr(0x04,0);wr(0x05,0);wr(0x06,0);return false;}
 while(n--){if(!rd(0x07,b,6))return false;
 *red=(((uint32_t)b[0]<<16)|((uint32_t)b[1]<<8)|b[2])&0x3ffffu;
 *ir=(((uint32_t)b[3]<<16)|((uint32_t)b[4]<<8)|b[5])&0x3ffffu; *fresh=true;}
 return true;
}
