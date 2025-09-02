// Copyright (c) 2023 Samuli Nyman
// SPDX-License-Identifier: MIT

#include "baro.h"
#include "Arduino.h"
#include "LPS35HW.h"
#include "Wire.h"

LPS35HW *lps = nullptr;

uint8_t baro_address = 0b1011100;

void baroUseAlternativeAddress()
{
    baro_address = 0b1011101;
}

uint8_t initBaro(TwoWire *wire)
{
    if (lps) {
        delete lps; // Free the existing instance, if any
    }

    lps = new LPS35HW(baro_address); 

    if (!lps->begin(wire)) { 
        return 1;
    }
    
    lps->setLowPassFilter(LPS35HW::LowPassFilter_ODR20); 
    lps->setOutputRate(LPS35HW::OutputRate_75Hz); 
    return 0;
}

float readPressure()
{
    return lps ? lps->readPressure() : NAN;
}

float readTemperature()
{
    return lps ? lps->readTemp() : NAN;
}

