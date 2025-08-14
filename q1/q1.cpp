#include <wx/wx.h>
#include <string>
#include <vector>
#include <sstream>

class Vehicle {
protected:
    int id;
    std::string brand;
    int year;

public:
    Vehicle(int id_, const std::string& brand_, int year_)
        : id(id_), brand(brand_), year(year_) {}

    virtual ~Vehicle() {}

    int GetId() const { return id; }
    std::string GetBrand() const { return brand; }
    int GetYear() const { return year; }

    virtual std::string GetInfo() const {
        std::ostringstream oss;
        oss << "Vehicle ID: " << id
            << ", Brand: " << brand
            << ", Year: " << year;
        return oss.str();
    }

    virtual std::string getData() const = 0;
};

class Car : public Vehicle {
private:
    int doors;
    std::string fuelType;
    double km;
    double litre;

public:
    Car(int id, const std::string& brand, int year, int doors, const std::string& fuelType, double km, double litre)
        : Vehicle(id, brand, year), doors(doors), fuelType(fuelType), km(km), litre(litre) {}

    void datainput(double kms, double flitre) {
        km = kms;
        litre = flitre;
    }

    double CalcEfficiency() const {
        return (litre != 0) ? (km / litre) : 0;
    }

    std::string getData() const override {
        std::ostringstream oss;
        oss << Vehicle::GetInfo() << "\n";
        oss << "Doors: " << doors << "\n";
        oss << "Fuel Type: " << fuelType << "\n";
        oss << "Distance (km): " << km << "\n";
        oss << "Fuel Used (litres): " << litre << "\n";
        oss << "Fuel Efficiency (km/litre): " << CalcEfficiency() << "\n";
        return oss.str();
    }
};

class Truck : public Vehicle {
private:
    double cargoCapacity;
    double weightcap;

public:
    Truck(int id, const std::string& brand, int year, double cargoCapacity, double weightcap)
        : Vehicle(id, brand, year), cargoCapacity(cargoCapacity), weightcap(weightcap) {}

    void setPayload(double cargo, double weight) {
        cargoCapacity = cargo;
        weightcap = weight;
    }

    double calcMaxPayload() const {
        if (cargoCapacity >= 20)
            return 25;
        else if (cargoCapacity >= 10)
            return 16;
        else
            return weightcap;
    }

    std::string getData() const override {
        std::ostringstream oss;
        oss << Vehicle::GetInfo() << "\n";
        oss << "Cargo Capacity: " << cargoCapacity << " tons\n";
        oss << "Weight Capacity: " << calcMaxPayload() << " tons\n";
        return oss.str();
    }
};

class Motorcycle : public Vehicle {
private:
    std::string type;
    bool offRoad;

public:
    Motorcycle(int id, const std::string& brand, int year, const std::string& type, bool offRoad)
        : Vehicle(id, brand, year), type(type), offRoad(offRoad) {}

    std::string getData() const override {
        std::ostringstream oss;
        oss << Vehicle::GetInfo() << "\n";
        oss << "Type: " << type << "\n";
        oss << "Off-Road: " << (offRoad ? "Yes" : "No") << "\n";
        return oss.str();
    }
};

class MyFrame : public wxFrame {
private:
    wxListBox* vehicleList;
    wxTextCtrl* infoDisplay;
    std::vector<Vehicle*> vehicles;

public:
    MyFrame() : wxFrame(nullptr, wxID_ANY, "Vehicle Info", wxPoint(50, 50), wxSize(500, 400)) {
        wxPanel* panel = new wxPanel(this);
        wxBoxSizer* sizer = new wxBoxSizer(wxHORIZONTAL);

        vehicleList = new wxListBox(panel, wxID_ANY, wxDefaultPosition, wxSize(200, 300));
        infoDisplay = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxSize(250, 300), wxTE_MULTILINE | wxTE_READONLY);

        sizer->Add(vehicleList, 0, wxALL | wxEXPAND, 5);
        sizer->Add(infoDisplay, 1, wxALL | wxEXPAND, 5);
        panel->SetSizer(sizer);

        vehicles.push_back(new Car(1, "Toyota", 2020, 4, "Petrol", 0, 0));
        vehicles.push_back(new Truck(2, "Volvo", 2018, 15.5, 8.0));
        vehicles.push_back(new Motorcycle(3, "Honda", 2022, "Sport", true));

        static_cast<Car*>(vehicles[0])->datainput(300, 10);
        static_cast<Truck*>(vehicles[1])->setPayload(15.5, 8.0);

        for (auto v : vehicles) {
            if (dynamic_cast<Car*>(v))
                vehicleList->Append("Car: " + v->GetBrand());
            else if (dynamic_cast<Truck*>(v))
                vehicleList->Append("Truck: " + v->GetBrand());
            else if (dynamic_cast<Motorcycle*>(v))
                vehicleList->Append("Motorcycle: " + v->GetBrand());
            else
                vehicleList->Append(v->GetBrand());
        }

        vehicleList->Bind(wxEVT_LISTBOX, &MyFrame::OnSelect, this);
    }

    ~MyFrame() {
        for (auto v : vehicles) delete v;
    }

    void OnSelect(wxCommandEvent& event) {
        int sel = vehicleList->GetSelection();
        if (sel != wxNOT_FOUND) {
            infoDisplay->SetValue(vehicles[sel]->getData());
        }
    }
};

class MyApp : public wxApp {
public:
    bool OnInit() override {
        MyFrame* frame = new MyFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);
