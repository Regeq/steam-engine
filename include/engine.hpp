#pragma once

#include <string>
#include <cstdint>

class Engine {
    public:
    struct EngineSpecs {
        std::string name        = "Hollow can of coke";
        int power               = 1;    // in watts
        uint8_t efficiency      = 1;    // in percent
        int weight              = 14;   // in grams
        int fuelConsumption     = 1;    // in grams per second
        int waterConsumption    = 1;    // in milliliters per second
    };
    
    struct EngineState {
        int currentPower;
        int currentTemperature;
        
    };
    
    Engine();

    const EngineSpecs& getSpecs() const { return specs; }

    private:
        EngineSpecs specs;
        EngineState state;
        
        void loadSpecsFromCSV();
};