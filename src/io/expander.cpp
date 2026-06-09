#include "expander.h"
#include <Wire.h>

#define MCP_IODIRA  0x00
#define MCP_IODIRB  0x01
#define MCP_GPIOA   0x12
#define MCP_GPIOB   0x13
#define MCP_OLATA   0x14
#define MCP_OLATB   0x15

static uint8_t _outA = 0x00;
static uint8_t _outB = 0x00;

static void _write(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MCP23017_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

static uint8_t _read(uint8_t reg) {
    Wire.beginTransmission(MCP23017_ADDR);
    Wire.write(reg);
    Wire.endTransmission();
    Wire.requestFrom((uint8_t)MCP23017_ADDR, (uint8_t)1);
    return Wire.read();
}

void expander_init() {
    Wire.begin(I2C_SDA, I2C_SCL);
    _write(MCP_IODIRA, 0xFF); // Port A : tout en entrée par défaut
    _write(MCP_IODIRB, 0x00); // Port B : tout en sortie
}

void expander_pinMode(uint8_t pin, uint8_t mode) {
    uint8_t reg = (pin < 8) ? MCP_IODIRA : MCP_IODIRB;
    uint8_t bit = pin % 8;
    uint8_t val = _read(reg);
    if (mode == INPUT || mode == INPUT_PULLUP)
        val |= (1 << bit);
    else
        val &= ~(1 << bit);
    _write(reg, val);
}

void expander_digitalWrite(uint8_t pin, bool val) {
    if (pin < 8) {
        if (val) _outA |= (1 << pin); else _outA &= ~(1 << pin);
        _write(MCP_OLATA, _outA);
    } else {
        uint8_t b = pin - 8;
        if (val) _outB |= (1 << b); else _outB &= ~(1 << b);
        _write(MCP_OLATB, _outB);
    }
}

bool expander_digitalRead(uint8_t pin) {
    uint8_t reg = (pin < 8) ? MCP_GPIOA : MCP_GPIOB;
    uint8_t val = _read(reg);
    return (val >> (pin % 8)) & 0x01;
}
