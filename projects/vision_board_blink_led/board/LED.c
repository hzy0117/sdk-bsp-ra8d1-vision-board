#include "rtthread.h"
#include "LED.h"       // 包含LED头文件

// 定义LED设备结构体
struct led_device {
    struct rt_device dev;
    rt_uint8_t blue_status;  // 蓝色LED状态（0-熄灭，1-点亮）
    rt_uint8_t green_status; // 绿色LED状态
};

static struct led_device led_dev;  // 静态LED设备实例

// LED设备控制函数
static rt_err_t led_control(rt_device_t dev, int cmd, void *args)
{
    struct led_device *led = (struct led_device *)dev;

    switch (cmd)
    {
        case 0: // 蓝色LED熄灭
            rt_pin_write(LED_BLUE_PIN, PIN_HIGH);  
            led->blue_status = 0;
            return RT_EOK;
        case 1: // 蓝色LED点亮
            rt_pin_write(LED_BLUE_PIN, PIN_LOW); 
            led->blue_status = 1;
            return RT_EOK;
        case 2: // 绿色LED熄灭
            rt_pin_write(LED_GREEN_PIN, PIN_HIGH); 
            led->green_status = 0;
            return RT_EOK;
        case 3: // 绿色LED点亮
             rt_pin_write(LED_GREEN_PIN, PIN_LOW); 
             led->green_status = 1;
             return RT_EOK;
        default:
            return RT_ERROR;
    }
} 

// LED设备初始化函数
rt_err_t led_device_init(void)
{
    rt_err_t ret;
    
    // 初始化LED引脚为输出模式
    rt_pin_mode(LED_BLUE_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(LED_GREEN_PIN, PIN_MODE_OUTPUT);
    
    // 初始化为熄灭状态（高电平）
    rt_pin_write(LED_BLUE_PIN, PIN_HIGH);
    rt_pin_write(LED_GREEN_PIN, PIN_HIGH);

    // 初始化设备结构体
    led_dev.blue_status = 0;
    led_dev.green_status = 0;
    led_dev.dev.type = RT_Device_Class_Char;
    led_dev.dev.rx_indicate = RT_NULL;
    led_dev.dev.tx_complete = RT_NULL;
    led_dev.dev.init = RT_NULL;
    led_dev.dev.open = RT_NULL;
    led_dev.dev.close = RT_NULL;
    led_dev.dev.read = RT_NULL;
    led_dev.dev.write = RT_NULL;
    led_dev.dev.control = led_control;
    
    // 注册设备（使用正确的设备名宏）
    ret = rt_device_register(&led_dev.dev, LED_BLUE_DEVICE_NAME, RT_DEVICE_FLAG_RDWR);
    
    return ret;
}

// 蓝色LED点亮函数
void led_on(void)
{
    rt_device_t dev;
    
    // 查找LED设备
    dev = rt_device_find(LED_BLUE_DEVICE_NAME);
    if (dev)
    {
        // 发送点亮命令
        rt_device_control(dev, 1, RT_NULL);
    }
}

// 蓝色LED熄灭函数
void led_off(void)
{
    rt_device_t dev;
    
    // 查找LED设备
    dev = rt_device_find(LED_BLUE_DEVICE_NAME);
    if (dev)
    {
        // 发送熄灭命令
        rt_device_control(dev, 0, RT_NULL);
    }
}

// 绿色LED点亮函数
void led_green_on(void)
{
    rt_device_t dev = rt_device_find(LED_BLUE_DEVICE_NAME); // 共用led0设备
    if (dev)
    {
        rt_device_control(dev, 3, RT_NULL); // 命令3：绿色点亮
    }
}

// 绿色LED熄灭函数
void led_green_off(void)
{
    rt_device_t dev = rt_device_find(LED_BLUE_DEVICE_NAME);
    if (dev)
    {
        rt_device_control(dev, 2, RT_NULL); // 命令2：绿色熄灭
    }
}

// 蓝色LED点亮的MSH命令
static void ledon_cmd(int argc, char **argv)
{
    led_on();
    rt_kprintf("Blue LED turned on!\n");
}
MSH_CMD_EXPORT(ledon_cmd, Turn on blue LED); // 导出命令

// 蓝色LED熄灭的MSH命令
static void ledoff_cmd(int argc, char **argv)
{
    led_off();
    rt_kprintf("Blue LED turned off!\n");
}
MSH_CMD_EXPORT(ledoff_cmd, Turn off blue LED); // 导出命令

// 绿色LED点亮的MSH命令
static void ledgreenon_cmd(int argc, char **argv)
{
    led_green_on();
    rt_kprintf("Green LED turned on!\n");
}
MSH_CMD_EXPORT(ledgreenon_cmd, Turn on green LED); // 导出命令

// 绿色LED熄灭的MSH命令
static void ledgreenoff_cmd(int argc, char **argv)
{
    led_green_off();
    rt_kprintf("Green LED turned off!\n");
}
MSH_CMD_EXPORT(ledgreenoff_cmd, Turn off green LED); // 导出命令
// 在文件末尾添加，将LED设备初始化加入系统初始化流程
INIT_DEVICE_EXPORT(led_device_init);