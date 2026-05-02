# HAL PLL System Clock

### What this project is
This project is created to learn what is the Phase-locked loop clock is. How to increase the system clock frequency using
PLL. Learn its architecture and how it works.
This project is developed accordingly to online course [Mastering Microcontroller: Timers, PWM, CAN, Low Power(MCU2)](https://www.udemy.com/course/microcontroller-programming-stm32-timers-pwm-can-bus-protocol/learn) by Kiran Nayak (FastBit Embedded Brain Academy).

### What actually this program does
- configures System Clock as PLL via HSI
- configures peripheral buses clocks 
- allows us to set different PLL frequencies
- display results over USART at minicom serial monitor

### Used devices
- MCU: **STM32F407VET6**
- CPU: **ARM Cortex-M4**
- Debugger: **WeAct 1.0**
- USART converter: **Embedded WeAct 1.0 USART converter**

### Used software and documentation
- Programming language: **C**
- Implementation: **HAL**
- IDE: **CLion**
- STM32 Project editor: **STM32CubeMX**
- Reference Manual: **RM0090**
- Serial monitor: **Minicom**