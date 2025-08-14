#include <wx/wx.h>
#include <cmath>
#include <string>
#include <sstream>
#include <bitset>

class CalculatorBase {
protected:
    double currentValue;
    double memoryValue;
public:
    CalculatorBase() : currentValue(0), memoryValue(0) {}
    virtual ~CalculatorBase() {}
    void Clear() { currentValue = 0; }
    void ResetMemory() { memoryValue = 0; }
    void SetValue(double val) { currentValue = val; }
    double GetValue() const { return currentValue; }
    double Add(double val) { return currentValue += val; }
    double Subtract(double val) { return currentValue -= val; }
    double Multiply(double val) { return currentValue *= val; }
    double Divide(double val) { return (val != 0) ? currentValue /= val : currentValue; }
};

class ProgrammerCalculator : public CalculatorBase {
public:
    enum Base { BIN = 2, OCT = 8, DEC = 10, HEX = 16 };
private:
    Base numberBase;
    bool bitMode;
public:
    ProgrammerCalculator() : numberBase(DEC), bitMode(true) {}
    void SetBase(Base b) { numberBase = b; }
    Base GetBase() const { return numberBase; }
    std::string ConvertBase(unsigned int value) const {
        std::ostringstream oss;
        switch (numberBase) {
            case BIN: return std::bitset<32>(value).to_string();
            case OCT: oss << std::oct << value; break;
            case DEC: oss << std::dec << value; break;
            case HEX: oss << std::hex << value; break;
        }
        return oss.str();
    }
    unsigned int AND(unsigned int a, unsigned int b) { return a & b; }
    unsigned int OR(unsigned int a, unsigned int b) { return a | b; }
    unsigned int XOR(unsigned int a, unsigned int b) { return a ^ b; }
    unsigned int ShiftLeft(unsigned int a, int bits) { return a << bits; }
    unsigned int ShiftRight(unsigned int a, int bits) { return a >> bits; }
};

class ScientificCalculator : public CalculatorBase {
public:
    enum Mode { DEGREES, RADIANS };
private:
    Mode trigMode;
public:
    ScientificCalculator() : trigMode(DEGREES) {}
    void SetTrigMode(Mode mode) { trigMode = mode; }
    Mode GetTrigMode() const { return trigMode; }
    void MemoryAdd(double val) { memoryValue += val; }
    double MemoryRecall() const { return memoryValue; }
    void MemoryClear() { memoryValue = 0; }
    double Sin(double angle) { return std::sin(ToRadians(angle)); }
    double Cos(double angle) { return std::cos(ToRadians(angle)); }
    double Tan(double angle) { return std::tan(ToRadians(angle)); }
private:
    double ToRadians(double angle) const { return (trigMode == DEGREES) ? angle * M_PI / 180.0 : angle; }
};

class CalcFrame : public wxFrame {
private:
    wxTextCtrl* inputA;
    wxTextCtrl* inputB;
    wxTextCtrl* display;
    wxChoice* baseChoice;
    wxChoice* modeChoice;
    wxStaticText* operationLabel;
    ProgrammerCalculator progCalc;
    ScientificCalculator sciCalc;
    bool isProgrammerMode;

public:
    CalcFrame() : wxFrame(NULL, wxID_ANY, "Calculator", wxDefaultPosition, wxSize(500, 250)), isProgrammerMode(true) {
        wxPanel* panel = new wxPanel(this, -1);

        modeChoice = new wxChoice(panel, wxID_ANY, wxPoint(10, 10), wxSize(120, 30));
        modeChoice->Append("Programmer");
        modeChoice->Append("Scientific");
        modeChoice->SetSelection(0);

        baseChoice = new wxChoice(panel, wxID_ANY, wxPoint(140, 10), wxSize(100, 30));
        baseChoice->Append("BIN");
        baseChoice->Append("OCT");
        baseChoice->Append("DEC");
        baseChoice->Append("HEX");
        baseChoice->SetSelection(2);

        new wxStaticText(panel, wxID_ANY, "A:", wxPoint(10, 50));
        inputA = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(40, 50), wxSize(80, 30));
        new wxStaticText(panel, wxID_ANY, "B:", wxPoint(130, 50));
        inputB = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(160, 50), wxSize(80, 30));

        operationLabel = new wxStaticText(panel, wxID_ANY, "Operation: ", wxPoint(10, 90), wxSize(300, 30));
        display = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(10, 130), wxSize(460, 30), wxTE_READONLY);

        wxButton* btnAnd = new wxButton(panel, 1001, "AND", wxPoint(10, 170), wxSize(80, 30));
        wxButton* btnOr  = new wxButton(panel, 1002, "OR", wxPoint(100, 170), wxSize(80, 30));
        wxButton* btnXor = new wxButton(panel, 1003, "XOR", wxPoint(190, 170), wxSize(80, 30));
        wxButton* btnSin = new wxButton(panel, 1004, "Sin", wxPoint(280, 170), wxSize(60, 30));
        wxButton* btnCos = new wxButton(panel, 1005, "Cos", wxPoint(350, 170), wxSize(60, 30));
        wxButton* btnTan = new wxButton(panel, 1006, "Tan", wxPoint(420, 170), wxSize(60, 30));

        Bind(wxEVT_BUTTON, &CalcFrame::OnAnd, this, 1001);
        Bind(wxEVT_BUTTON, &CalcFrame::OnOr, this, 1002);
        Bind(wxEVT_BUTTON, &CalcFrame::OnXor, this, 1003);
        Bind(wxEVT_BUTTON, &CalcFrame::OnSin, this, 1004);
        Bind(wxEVT_BUTTON, &CalcFrame::OnCos, this, 1005);
        Bind(wxEVT_BUTTON, &CalcFrame::OnTan, this, 1006);
        modeChoice->Bind(wxEVT_CHOICE, &CalcFrame::OnModeChanged, this);
        baseChoice->Bind(wxEVT_CHOICE, &CalcFrame::OnBaseChanged, this);

        UpdateUI();
    }

    unsigned int GetInput(wxTextCtrl* ctrl) {
        long val = 0;
        ctrl->GetValue().ToLong(&val);
        return static_cast<unsigned int>(val);
    }

    double GetInputDouble(wxTextCtrl* ctrl) {
        double val = 0;
        ctrl->GetValue().ToDouble(&val);
        return val;
    }

    void OnModeChanged(wxCommandEvent&) {
        isProgrammerMode = (modeChoice->GetSelection() == 0);
        UpdateUI();
    }

    void OnBaseChanged(wxCommandEvent&) {
        switch (baseChoice->GetSelection()) {
            case 0: progCalc.SetBase(ProgrammerCalculator::BIN); break;
            case 1: progCalc.SetBase(ProgrammerCalculator::OCT); break;
            case 2: progCalc.SetBase(ProgrammerCalculator::DEC); break;
            case 3: progCalc.SetBase(ProgrammerCalculator::HEX); break;
        }
    }

    void UpdateUI() {
        bool prog = isProgrammerMode;
        baseChoice->Enable(prog);
        inputB->Enable(prog);
        operationLabel->SetLabel(prog ? "Operation: A <op> B" : "Operation: Trigonometric (A only)");
    }

    void OnAnd(wxCommandEvent&) {
        if (!isProgrammerMode) return;
        unsigned int a = GetInput(inputA);
        unsigned int b = GetInput(inputB);
        std::string opStr = "AND";
        std::string msg = "A (" + progCalc.ConvertBase(a) + ") " + opStr + " B (" + progCalc.ConvertBase(b) + ")";
        unsigned int result = progCalc.AND(a, b);
        display->SetValue(msg + " = " + progCalc.ConvertBase(result));
        operationLabel->SetLabel("Operation: " + msg);
    }
    void OnOr(wxCommandEvent&) {
        if (!isProgrammerMode) return;
        unsigned int a = GetInput(inputA);
        unsigned int b = GetInput(inputB);
        std::string opStr = "OR";
        std::string msg = "A (" + progCalc.ConvertBase(a) + ") " + opStr + " B (" + progCalc.ConvertBase(b) + ")";
        unsigned int result = progCalc.OR(a, b);
        display->SetValue(msg + " = " + progCalc.ConvertBase(result));
        operationLabel->SetLabel("Operation: " + msg);
    }
    void OnXor(wxCommandEvent&) {
        if (!isProgrammerMode) return;
        unsigned int a = GetInput(inputA);
        unsigned int b = GetInput(inputB);
        std::string opStr = "XOR";
        std::string msg = "A (" + progCalc.ConvertBase(a) + ") " + opStr + " B (" + progCalc.ConvertBase(b) + ")";
        unsigned int result = progCalc.XOR(a, b);
        display->SetValue(msg + " = " + progCalc.ConvertBase(result));
        operationLabel->SetLabel("Operation: " + msg);
    }
    void OnSin(wxCommandEvent&) {
        if (isProgrammerMode) return;
        double a = GetInputDouble(inputA);
        double result = sciCalc.Sin(a);
        std::ostringstream oss;
        oss << "Sin(" << a << ") = " << result;
        display->SetValue(oss.str());
        operationLabel->SetLabel("Operation: Sin(A)");
    }
    void OnCos(wxCommandEvent&) {
        if (isProgrammerMode) return;
        double a = GetInputDouble(inputA);
        double result = sciCalc.Cos(a);
        std::ostringstream oss;
        oss << "Cos(" << a << ") = " << result;
        display->SetValue(oss.str());
        operationLabel->SetLabel("Operation: Cos(A)");
    }
    void OnTan(wxCommandEvent&) {
        if (isProgrammerMode) return;
        double a = GetInputDouble(inputA);
        double result = sciCalc.Tan(a);
        std::ostringstream oss;
        oss << "Tan(" << a << ") = " << result;
        display->SetValue(oss.str());
        operationLabel->SetLabel("Operation: Tan(A)");
    }
};

class CalcApp : public wxApp {
public:
    virtual bool OnInit() {
        CalcFrame* frame = new CalcFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(CalcApp);
