#include "app.h"
#include "app_log.h"
#include "sl_sleeptimer.h"
#include "sl_component_catalog.h"
#include "max30102.h"
#include "max6675.h"
#ifdef SL_CATALOG_BLUETOOTH_PRESENT
#include "sl_bluetooth.h"
static uint8_t adv=0xff;
#endif
static sl_sleeptimer_timer_handle_t timer;
static volatile bool due;
static bool optical, temp_ok, optical_ok;
static uint32_t red,ir;
static uint16_t q,seq;
static unsigned ticks;
static void tick(sl_sleeptimer_timer_handle_t *h,void *d){(void)h;(void)d;due=true;}
#ifdef SL_CATALOG_BLUETOOTH_PRESENT
static void publish(void){
 uint8_t packet[29]={2,1,6,15,0xff,0xff,0xff,1,
 (uint8_t)((optical_ok?1:0)|(temp_ok?2:0)),(uint8_t)seq,(uint8_t)(seq>>8),
 (uint8_t)red,(uint8_t)(red>>8),(uint8_t)(red>>16),
 (uint8_t)ir,(uint8_t)(ir>>8),(uint8_t)(ir>>16),
 (uint8_t)q,(uint8_t)(q>>8),9,9,'S','R','_','T','E','S','T','1'};
 if(adv!=0xff && sl_bt_legacy_advertiser_set_data(adv,0,sizeof(packet),packet)!=SL_STATUS_OK)app_log("BLE data error\r\n");
}
void sl_bt_on_event(sl_bt_msg_t *evt){
 if(SL_BT_MSG_ID(evt->header)!=sl_bt_evt_system_boot_id)return;
 if(sl_bt_advertiser_create_set(&adv)!=SL_STATUS_OK)return;
 if(sl_bt_advertiser_set_timing(adv,160,160,0,0)!=SL_STATUS_OK)return;
 publish();
 if(sl_bt_legacy_advertiser_start(adv,sl_bt_legacy_advertiser_non_connectable)!=SL_STATUS_OK)app_log("BLE start error\r\n");
}
#endif
void app_init(void){
 max6675_init(); optical=max30102_init();
 app_log("Smart Recovery TEST MAX30102 init=%u\r\n",(unsigned)optical);
 if(sl_sleeptimer_start_periodic_timer_ms(&timer,20,tick,0,0,0)!=SL_STATUS_OK)app_log("Timer error\r\n");
}
void app_process_action(void){
 if(!due)return; due=false;
 bool fresh=false;
 if(optical){if(!max30102_read(&red,&ir,&fresh))optical_ok=false;else if(fresh)optical_ok=true;}
 if(++ticks<50)return; ticks=0; ++seq;
 temp_ok=max6675_read(&q);
 app_log("SEQ=%u,RED=%lu,IR=%lu,TEMP_Q=%u,OPT_OK=%u,TEMP_OK=%u\r\n",(unsigned)seq,(unsigned long)red,(unsigned long)ir,(unsigned)q,(unsigned)optical_ok,(unsigned)temp_ok);
#ifdef SL_CATALOG_BLUETOOTH_PRESENT
 publish();
#endif
 optical_ok=false;
 if(!optical)optical=max30102_init();
}
