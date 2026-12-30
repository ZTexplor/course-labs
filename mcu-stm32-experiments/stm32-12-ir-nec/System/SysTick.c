#include "SysTick.h"

/* 教材流程里调用 SysTick_Init(72)；本模板延时由 Delay.c 基于 SysTick 直接
 * 一次一配，无需统一初始化，这里保留空实现以对齐教材调用。
 * 若使用没有 Delay.c 的纯课程模板，把 delay_us / delay_ms 两个函数
 * 从 Delay.c 搬到本文件即可。
 */

void SysTick_Init(u8 sysclk)
{
    (void)sysclk;
}
