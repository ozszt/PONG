#include <stdint.h>
#include <pic32mx.h> 

void I2C_init(void); 
void write_to_EEPROM(int address, uint8_t data);
uint8_t read_from_EEPROM(int address);
