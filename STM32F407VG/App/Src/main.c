/**
 * @file main.c
 * @brief Main application testing DIO MCAL module (AUTOSAR R25-11)
 */
#include "Dio.h"

int main(void) {
    while(1) {
        /* Toggle Discovery LEDs using DIO Driver */
        Dio_WriteChannel(DioConf_DioChannel_PD12, STD_HIGH);
        Dio_WriteChannel(DioConf_DioChannel_PD13, STD_LOW);
        
        for(volatile int i = 0; i < 500000; i++);

        Dio_WriteChannel(DioConf_DioChannel_PD12, STD_LOW);
        Dio_WriteChannel(DioConf_DioChannel_PD13, STD_HIGH);
        
        for(volatile int i = 0; i < 500000; i++);
    }
}
