#ifndef __LIGHT_H
#define __LIGHT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "adc.h"  // 使用项目中已有的ADC配置

/**
 * @brief  读取光敏传感器ADC原始值(12位ADC：0~4095)
 * @retval ADC原始值 uint16_t
 */
uint16_t PS_Read_ADC(void);

/**
 * @brief  读取光敏传感器电压值(mV)
 * @retval 电压值 单位：毫伏
 */
uint16_t PS_Read_Voltage(void);

/**
 * @brief  判断光照强度
 * @retval 0=强光  1=正常光  2=弱光  3=黑暗
 */
uint8_t PS_Read_LightLevel(void);

#ifdef __cplusplus
}
#endif

#endif