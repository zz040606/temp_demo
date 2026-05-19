#include "light.h"
#include "stm32f1xx_hal.h"

/**
 * @brief  读取一次ADC原始值
 * @retval ADC 12位值 0~4095
 * @note   使用项目中已有的ADC配置(adc.c)
 */
uint16_t PS_Read_ADC(void)
{
    // 启动ADC转换
    HAL_ADC_Start(&hadc1);
    
    // 等待转换完成，超时时间10ms
    if(HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        // 获取转换结果
        return HAL_ADC_GetValue(&hadc1);
    }
    
    // 转换失败返回0
    return 0;
}

/**
 * @brief  读取传感器电压(mV)
 * @note   3.3V参考电压：1mV = 3300/4095 ≈ 0.8056
 */
uint16_t PS_Read_Voltage(void)
{
    uint16_t adc_val = PS_Read_ADC();
    return (uint16_t)(adc_val * 3300 / 4095);
}

/**
 * @brief  读取光照等级
 * @retval 0 强光   1 正常光   2 弱光   3 黑暗
 * @note   阈值可根据你的硬件分压电路自由调整
 */
uint8_t PS_Read_LightLevel(void)
{
    uint16_t adc_val = PS_Read_ADC();
    
    if(adc_val < 1000)  return 0;   // 强光（电阻小，电压低）
    else if(adc_val < 2500) return 1; // 正常光
    else if(adc_val < 3500) return 2; // 弱光
    else                return 3;   // 黑暗（电阻大，电压高）
}



