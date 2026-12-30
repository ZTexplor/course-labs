#include "stm32f10x.h"

GPIO_TypeDef *g_port = GPIOA;
u16 g_pin = GPIO_Pin_0;
u8  g_err = 0;

void delay_us(u32 us)
{
    u32 n;
    SysTick->LOAD = 72 * us - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = 0x00000005;
    do
    {
        n = SysTick->CTRL;
    } while ((n & 0x00010000) == 0 && (n & 0x00000004));
    SysTick->CTRL = 0x00000000;
}

void delay_ms(u32 ms)
{
    while (ms >= 10) { delay_us(10000); ms -= 10; }
    if (ms) delay_us(ms * 1000);
}

#define LCD_RS_PORT    GPIOA
#define LCD_RS_PIN     GPIO_Pin_8
#define LCD_RW_PORT    GPIOA
#define LCD_RW_PIN     GPIO_Pin_9
#define LCD_EN_PORT    GPIOA
#define LCD_EN_PIN     GPIO_Pin_10

static void lcd_data_out(u8 dat)
{
    GPIOB->ODR = (GPIOB->ODR & 0x00FF) | ((u32)dat << 8);
}

void lcd_write_cmd(u8 cmd)
{
    GPIO_ResetBits(LCD_RS_PORT, LCD_RS_PIN);
    GPIO_ResetBits(LCD_RW_PORT, LCD_RW_PIN);
    lcd_data_out(cmd);
    GPIO_SetBits(LCD_EN_PORT, LCD_EN_PIN);
    delay_us(10);
    GPIO_ResetBits(LCD_EN_PORT, LCD_EN_PIN);
    delay_ms(2);
}

void lcd_write_data(u8 dat)
{
    GPIO_SetBits(LCD_RS_PORT, LCD_RS_PIN);
    GPIO_ResetBits(LCD_RW_PORT, LCD_RW_PIN);
    lcd_data_out(dat);
    GPIO_SetBits(LCD_EN_PORT, LCD_EN_PIN);
    delay_us(10);
    GPIO_ResetBits(LCD_EN_PORT, LCD_EN_PIN);
    delay_ms(1);
}

void LCD_Init(void)
{
    GPIO_InitTypeDef g;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);

    g.GPIO_Pin   = LCD_RS_PIN | LCD_RW_PIN | LCD_EN_PIN;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LCD_RS_PORT, &g);

    g.GPIO_Pin = GPIO_Pin_8  | GPIO_Pin_9  | GPIO_Pin_10 | GPIO_Pin_11 |
                 GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOB, &g);

    delay_ms(15);
    lcd_write_cmd(0x38);
    lcd_write_cmd(0x38);
    lcd_write_cmd(0x38);
    lcd_write_cmd(0x0C);
    lcd_write_cmd(0x06);  
    lcd_write_cmd(0x01);  
    delay_ms(2);
}

void LCD_Clear(void)
{
    lcd_write_cmd(0x01);
    delay_ms(2);
}

void LCD_ShowChar(u8 line, u8 col, u8 ch)
{
    u8 addr = (line == 1) ? (0x80 + col) : (0xC0 + col);
    lcd_write_cmd(addr);
    lcd_write_data(ch);
}

void LCD_ShowString(u8 line, u8 col, const char *str)
{
    u8 addr = (line == 1) ? (0x80 + col) : (0xC0 + col);
    lcd_write_cmd(addr);
    while(*str) lcd_write_data((u8)*str++);
}

void LCD_ShowTemp(u8 line, u8 col, float v)
{
    int iv = (int)(v * 100.0f);
    u16 n;

    if(iv < 0) { LCD_ShowChar(line, col, '-'); iv = -iv; col++; }
    n = (u16)iv / 100;
    if(n >= 100) LCD_ShowChar(line, col++, '0' + n / 100);
    if(n >= 10)  LCD_ShowChar(line, col++, '0' + (n / 10) % 10);
    LCD_ShowChar(line, col++, '0' + n % 10);
    LCD_ShowChar(line, col++, '.');
    LCD_ShowChar(line, col++, '0' + (iv % 100) / 10);
    LCD_ShowChar(line, col++, '0' + iv % 10);
}

void LCD_ShowThreshold(u8 line, u8 col, char tag, int v)
{
    LCD_ShowChar(line, col++, tag);
    LCD_ShowChar(line, col++, ':');
    if(v < 0) { LCD_ShowChar(line, col++, '-'); v = -v; }
    if(v >= 100) LCD_ShowChar(line, col++, '0' + v / 100);
    if(v >= 10)  LCD_ShowChar(line, col++, '0' + (v / 10) % 10);
    LCD_ShowChar(line, col++, '0' + v % 10);
    LCD_ShowChar(line, col++, 'C');
}
#define LED_H_PORT    GPIOB
#define LED_H_PIN     GPIO_Pin_3  
#define LED_L_PORT    GPIOB
#define LED_L_PIN     GPIO_Pin_4   

void LED_Init(void)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin   = LED_H_PIN | LED_L_PIN;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_H_PORT, &g);
    GPIO_SetBits(LED_H_PORT, LED_H_PIN);
    GPIO_SetBits(LED_L_PORT, LED_L_PIN);
}

void LED_High_On(void)  { GPIO_ResetBits(LED_H_PORT, LED_H_PIN); }
void LED_High_Off(void)  { GPIO_SetBits(LED_H_PORT,  LED_H_PIN); }
void LED_Low_On(void)   { GPIO_ResetBits(LED_L_PORT, LED_L_PIN); }
void LED_Low_Off(void)  { GPIO_SetBits(LED_L_PORT,  LED_L_PIN); }

#define KEY1_PORT    GPIOB
#define KEY1_PIN     GPIO_Pin_2
#define KEY2_PORT    GPIOB
#define KEY2_PIN     GPIO_Pin_0 
#define KEY3_PORT    GPIOB
#define KEY3_PIN     GPIO_Pin_1 

#define KEY1_READ()  GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN)
#define KEY2_READ()  GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN)
#define KEY3_READ()  GPIO_ReadInputDataBit(KEY3_PORT, KEY3_PIN)

void KEY_Init(void)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin  = KEY1_PIN | KEY2_PIN | KEY3_PIN;
    g.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &g);
}

u8 KEY_Scan(void)
{
    static u8 k1 = 1, k2 = 1, k3 = 1;
    u8 code = 0;

    if(KEY1_READ() == 0 && k1 == 1) { delay_ms(20); if(KEY1_READ() == 0) code = 1; }
    k1 = KEY1_READ();

    if(KEY2_READ() == 0 && k2 == 1) { delay_ms(20); if(KEY2_READ() == 0) code = 2; }
    k2 = KEY2_READ();

    if(KEY3_READ() == 0 && k3 == 1) { delay_ms(20); if(KEY3_READ() == 0) code = 3; }
    k3 = KEY3_READ();

    return code;
}

void pin_out(GPIO_TypeDef *port, u16 pin)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin   = pin;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(port, &g);
}

void pin_in(GPIO_TypeDef *port, u16 pin)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin   = pin;
    g.GPIO_Mode  = GPIO_Mode_IPU;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(port, &g);
}

u8 ds_reset(GPIO_TypeDef *port, u16 pin)
{
    u32 i;
    pin_out(port, pin);
    GPIO_ResetBits(port, pin);
    delay_us(600);
    pin_in(port, pin);
    for (i = 0; i < 200; i++)
    {
        if (GPIO_ReadInputDataBit(port, pin) == 0)
        {
            delay_us(400);
            return 0;
        }
        delay_us(2);
    }
    return 1;
}

void ds_wbyte(GPIO_TypeDef *port, u16 pin, u8 dat)
{
    u8 i;
    for (i = 0; i < 8; i++)
    {
        if (dat & 0x01)
        {
            pin_out(port, pin);
            GPIO_ResetBits(port, pin);
            delay_us(1);
            pin_in(port, pin);
            delay_us(60);
        }
        else
        {
            pin_out(port, pin);
            GPIO_ResetBits(port, pin);
            delay_us(58);
            pin_in(port, pin);
            delay_us(4);
        }
        dat >>= 1;
    }
}

u8 ds_rbyte(GPIO_TypeDef *port, u16 pin)
{
    u8 i, k, dat = 0, bit;
    for (i = 0; i < 8; i++)
    {
        pin_out(port, pin);
        GPIO_ResetBits(port, pin);
        delay_us(2);
        pin_in(port, pin);
        delay_us(4);
        bit = 1;
        for (k = 0; k < 4; k++)
        {
            if (GPIO_ReadInputDataBit(port, pin) == 0)
            {
                bit = 0;
                break;
            }
            delay_us(2);
        }
        dat >>= 1;
        if (bit) dat |= 0x80;
        delay_us(50);
    }
    return dat;
}

u16 ds_read_raw(GPIO_TypeDef *port, u16 pin, u8 *err)
{
    u8 l, h;
    u16 raw;

    *err = 1;
    if (ds_reset(port, pin)) return 0;

    ds_wbyte(port, pin, 0xCC);
    ds_wbyte(port, pin, 0x44);
    delay_ms(750);

    if (ds_reset(port, pin)) return 0;

    ds_wbyte(port, pin, 0xCC);
    ds_wbyte(port, pin, 0xBE);
    l = ds_rbyte(port, pin);
    h = ds_rbyte(port, pin);
    raw = ((u16)h << 8) | l;

    if (raw == 0xFFFF || (raw & 0x0FF0) == 0x0FF0) return raw;

    *err = 0;
    return raw;
}

float DS18B20_Get_Temp(void)
{
    u16 temp;
    u8  a, b;
    float value;

    ds_reset(g_port, g_pin);
    ds_wbyte(g_port, g_pin, 0xCC);
    ds_wbyte(g_port, g_pin, 0x44);
    delay_ms(750);

    if (ds_reset(g_port, g_pin))
    {
        g_err = 1;
        return 0.0f;
    }

    ds_wbyte(g_port, g_pin, 0xCC);
    ds_wbyte(g_port, g_pin, 0xBE);
    a = ds_rbyte(g_port, g_pin);
    b = ds_rbyte(g_port, g_pin);

    temp = b;
    temp = (temp << 8) + a;

    if (temp == 0xFFFF || (temp & 0x0FF0) == 0x0FF0)
    {
        g_err = 2;
        return 0.0f;
    }

    g_err = 0;

    if ((temp & 0xF800) == 0xF800)
    {
        temp = (~temp) + 1;
        value = temp * (-0.0625f);
    }
    else
    {
        value = temp * 0.0625f;
    }
    return value;
}

int main(void)
{
    u8  key, mode = 0;
    int high = 50, low = 40;
    float temper;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB |
                          RCC_APB2Periph_AFIO, ENABLE);
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
    LED_Init();
    KEY_Init();
    LCD_Init();

    while (1)
    {
        temper = DS18B20_Get_Temp();

        key = KEY_Scan();
        if (key == 1)
        {
            mode++;
            if (mode > 2) mode = 0;
        }
        else if (key == 2)
        {
            if (mode == 1) high++;
            else if (mode == 2) low++;
        }
        else if (key == 3)
        {
            if (mode == 1) high--;
            else if (mode == 2) low--;
        }
        if (high > 99) high = 99;  if (high < -55) high = -55;
        if (low  > 99) low  = 99;  if (low  < -55) low  = -55;

        LCD_ShowString(1, 0, "Temp:");
        if (g_err == 1)      LCD_ShowString(1, 5, "NO DS");
        else if (g_err == 2) LCD_ShowString(1, 5, "ERR  ");
        else                 
				{
						LCD_ShowTemp(1, 5, temper);
						LCD_ShowString(1, 11, " 000");
				}
        LCD_ShowThreshold(2, 0, 'H', high);
        LCD_ShowThreshold(2, 6, 'L', low);

        if (g_err == 0 && temper >= high)
        {
            LCD_ShowString(2, 11, "HIGH");
            LED_High_On();  LED_Low_Off();
        }
        else if (g_err == 0 && temper <= low)
        {
            LCD_ShowString(2, 11, "LOW ");
            LED_Low_On();   LED_High_Off();
        }
        else
        {
            LCD_ShowString(2, 11, "----");
            LED_High_Off(); LED_Low_Off();
        }

        delay_ms(200);
    }
}
