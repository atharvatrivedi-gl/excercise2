#include <iostream>
#include <string>

class Peripheral {
protected:
    int id;
    std::string type;
public:
    Peripheral(int id, const std::string& type) : id(id), type(type) {}
    virtual ~Peripheral() {}
    
    int GetId() const { return id; }
    std::string GetType() const { return type; }
    
    void SetId(int id) { this->id = id; }
    void SetType(const std::string& type) { this->type = type; }

    virtual void DisplayInfo() const {
        std::cout << "Peripheral ID: " << id << ", Type: " << type << std::endl;
    }
};

class Sensor : public Peripheral {
protected:
    int measurement;
public:
    Sensor(int id, const std::string& type, int measurement)
        : Peripheral(id, type), measurement(measurement) {}
    
    int GetMeasurement() const { return measurement; }
    void SetMeasurement(int m) { measurement = m; }

    virtual void DisplayInfo() const override {
        Peripheral::DisplayInfo();
        std::cout << "Measurement: " << measurement << std::endl;
    }
};

class Actuator : public Peripheral {
protected:
    int power;
    bool isOn;
public:
    Actuator(int id, const std::string& type, int power)
        : Peripheral(id, type), power(power), isOn(false) {}
    
    int GetPower() const { return power; }
    void SetPower(int p) { power = p; }

    void TurnOn() { isOn = true; }
    void TurnOff() { isOn = false; }
    bool IsOn() const { return isOn; }

    virtual void DisplayInfo() const override {
        Peripheral::DisplayInfo();
        std::cout << "Power: " << power << "W, State: " << (isOn ? "On" : "Off") << std::endl;
    }
};

class TemperatureSensor : public Sensor {
private:
    std::string unit;
public:
    TemperatureSensor(int id, const std::string& type, int measurement, const std::string& unit)
        : Sensor(id, type, measurement), unit(unit) {}

    double ConvertCToF() const { return (measurement * 9.0 / 5.0) + 32; }
    double ConvertFToC() const { return (measurement - 32) * 5.0 / 9.0; }

    void DisplayInfo() const override {
        Sensor::DisplayInfo();
        std::cout << "Temperature: " << measurement << " " << unit << std::endl;
    }
};

class PressureSensor : public Sensor {
private:
    std::string unit;
public:
    PressureSensor(int id, const std::string& type, int measurement, const std::string& unit)
        : Sensor(id, type, measurement), unit(unit) {}

    double ConvertToPascals() const {
        if (unit == "atm") return measurement * 101325;
        if (unit == "bar") return measurement * 100000;
        return measurement; // Assume Pascals
    }

    void DisplayInfo() const override {
        Sensor::DisplayInfo();
        std::cout << "Pressure: " << measurement << " " << unit << std::endl;
    }
};

class MotorActuator : public Actuator {
private:
    std::string motorType;
    int speed;
public:
    MotorActuator(int id, const std::string& type, int power, const std::string& motorType, int speed = 0)
        : Actuator(id, type, power), motorType(motorType), speed(speed) {}

    void IncreaseSpeed(int delta) { speed += delta; }
    void DecreaseSpeed(int delta) { speed = (speed - delta > 0) ? speed - delta : 0; }
    void Stop() { speed = 0; }

    void DisplayInfo() const override {
        Actuator::DisplayInfo();
        std::cout << "Motor Type: " << motorType << ", Speed: " << speed << " RPM" << std::endl;
    }
};

// Example usage
int main() {
    // Example sensors and actuators
    TemperatureSensor temp(1, "Temperature Sensor", 25, "C");
    PressureSensor press(2, "Pressure Sensor", 1, "atm");
    MotorActuator motor(3, "Motor Actuator", 100, "Stepper", 1200);

    // Display initial info
    std::cout << "Initial Sensors and Actuators:\n";
    temp.DisplayInfo();
    press.DisplayInfo();
    motor.DisplayInfo();

    // Turn on motor and increase speed
    motor.TurnOn();
    motor.IncreaseSpeed(300);
    motor.DisplayInfo();

    // User input section
    std::cout << "\nAdd a new Temperature Sensor:\n";
    int id, measurement;
    std::string type, unit;
    std::cout << "Enter ID: ";
    std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter type: ";
    std::getline(std::cin, type);
    std::cout << "Enter measurement: ";
    std::cin >> measurement;
    std::cin.ignore();
    std::cout << "Enter unit (C/F): ";
    std::getline(std::cin, unit);

    TemperatureSensor userTemp(id, type, measurement, unit);
    std::cout << "You entered:\n";
    userTemp.DisplayInfo();

    std::cout << "\nAdd a new Pressure Sensor:\n";
    std::cout << "Enter ID: ";
    std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter type: ";
    std::getline(std::cin, type);
    std::cout << "Enter measurement: ";
    std::cin >> measurement;
    std::cin.ignore();
    std::cout << "Enter unit (atm/bar/Pa): ";
    std::getline(std::cin, unit);

    PressureSensor userPress(id, type, measurement, unit);
    std::cout << "You entered:\n";
    userPress.DisplayInfo();
}
