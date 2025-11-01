#ifndef LED_H
#define LED_H

#include <rtdevice.h>
#include "hal_data.h"  // 假设包含BSP相关定义

// LED引脚定义（根据硬件实际配置）
#define LED_BLUE_PIN    BSP_IO_PORT_01_PIN_02  // 蓝色LED引脚
#define LED_GREEN_PIN   BSP_IO_PORT_01_PIN_06  // 绿色LED引脚

// LED设备名（两个LED共用一个设备）
#define LED_BLUE_DEVICE_NAME "led0"  // 设备注册名称

#endif  // LED_H