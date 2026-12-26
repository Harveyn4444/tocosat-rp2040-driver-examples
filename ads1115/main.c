#include <stdio.h>
//#include <stdint.h>   //C99 allows for definitions like uint8_t

#include "pico/stdlib.h"	//Default pico lib

#include "inc/ads1115.h"


#define SDA1_PIN 14
#define SCL1_PIN 15
#define ADS_I2C_ADDRESSS 0x48

void init(void);

int main(){

    stdio_init_all();
    sleep_ms(3000);  // Wait 3 seconds for USB serial to enumerate

    init();
    ads1115_write_config(i2c1 , ADS_I2C_ADDRESSS);

    //Init read of AIN0_GND
    int16_t raw = ads1115_read_conversion(i2c1, ADS_I2C_ADDRESSS);
	float volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain

    int input = 0;

    while(1){
        
        switch(input){
            case 0:
                raw = ads1115_read(i2c1, ADS_I2C_ADDRESSS, MUX_AIN0_GND);
                volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain
                break;
            case 1:
                raw = ads1115_read(i2c1, ADS_I2C_ADDRESSS, MUX_AIN1_GND);
                volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain
                break;
            case 2:
                raw = ads1115_read(i2c1, ADS_I2C_ADDRESSS, MUX_AIN2_GND);
                volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain
                break;
            case 3:
                raw = ads1115_read(i2c1, ADS_I2C_ADDRESSS, MUX_AIN3_GND);
                volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain
                break;
            default:
                input = 0;
                break;
        }
		printf("Input: %d Raw: %d  Voltage: %.4f V\n", input,  raw, volts);
        if(input < 3){
            input++;
        } else {
            input = 0;
        }
        sleep_ms(1000);
    }
    return 0;
}

void init(void){

	//Initialise I2C port at 400 kHz
    i2c_init(i2c1, 400 * 1000);
    // Initialise I2C pins
    gpio_set_function(SDA1_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL1_PIN, GPIO_FUNC_I2C);

}