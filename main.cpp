#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class DecoherenceException : public exception {
private:
    string message;

public:
    DecoherenceException(string msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class ControlConsole {
private:
    string operatorName;
    string terminalCode;

public:
    ControlConsole(string opName, string code) : operatorName(opName), terminalCode(code) {}

    void logAccess() const {
        cout << "Monitored via Console [" << terminalCode << "] by Lead Operator: " << operatorName << endl;
    }
};

class DilutionRefrigerator {
private:
    double baseTempMilliKelvin;

public:
    DilutionRefrigerator(double temp) : baseTempMilliKelvin(temp) {}

    void verifyThermalState() const {
        if (baseTempMilliKelvin > 20.0) {
            throw DecoherenceException("CRITICAL THERMAL DRIFT: Cryostat exceeded 20 mK threshold.");
        }
        cout << "Dilution Refrigerator locked at " << fixed << setprecision(2)
             << baseTempMilliKelvin << " mK." << endl;
    }
};

class QuantumNode {
protected:
    string qpuID;
    bool entangledState;

public:
    static int activeNodes;

    QuantumNode(string id) : qpuID(id), entangledState(true) {
        activeNodes++;
    }

    virtual ~QuantumNode() {
        activeNodes--;
    }

    virtual void executeQuantumCircuit() = 0;

    friend ostream& operator<<(ostream& out, const QuantumNode& node) {
        out << "[QPU: " << node.qpuID << " | Coherence: " << (node.entangledState ? "STABLE" : "COLLAPSED") << "]";
        return out;
    }
};

int QuantumNode::activeNodes = 0;

class MicrowavePulseModule : virtual public QuantumNode {
protected:
    double pulseFrequencyGHz;

public:
    MicrowavePulseModule(string id, double freq) : QuantumNode(id), pulseFrequencyGHz(freq) {}

    void calibrateMicrowaveGate() {
        cout << "Microwave controller [" << qpuID << "] tuned to " << pulseFrequencyGHz << " GHz." << endl;
    }
};

class ErrorCorrectionModule : virtual public QuantumNode {
protected:
    double gateFidelityPct;

public:
    ErrorCorrectionModule(string id, double fidelity) : QuantumNode(id), gateFidelityPct(fidelity) {}

    void runSurfaceCode() {
        if (gateFidelityPct < 99.0) {
            throw DecoherenceException("FIDELITY FAULT: Surface code error rate exceeded tolerance.");
        }
        cout << "Quantum Error Correction [" << qpuID << "] gate fidelity: " << gateFidelityPct << "%." << endl;
    }
};

class SuperconductingQPU : public MicrowavePulseModule, public ErrorCorrectionModule {
private:
    DilutionRefrigerator cryostat;
    ControlConsole* assignedConsole;
    int logicalQubits;

public:
    SuperconductingQPU(string id, double freq, double fidelity, double tempMK, ControlConsole* console, int qubits)
        : QuantumNode(id),
          MicrowavePulseModule(id, freq),
          ErrorCorrectionModule(id, fidelity),
          cryostat(tempMK),
          assignedConsole(console),
          logicalQubits(qubits) {}

    ~SuperconductingQPU() {
        cout << "QPU " << qpuID << " qubits reset to ground state and cryostat warmed." << endl;
    }

    int operator+(const SuperconductingQPU& other) const {
        return this->logicalQubits + other.logicalQubits;
    }

    void executeQuantumCircuit() override {
        cout << "\n--- Quantum Processor Telemetry: " << *this << " ---" << endl;
        if (assignedConsole != nullptr) {
            assignedConsole->logAccess();
        }
        cryostat.verifyThermalState();
        calibrateMicrowaveGate();
        runSurfaceCode();
        cout << "Active Logical Qubits: " << logicalQubits << endl;
    }
};

int main() {
    ControlConsole mainConsole("Dr. Arsalan", "TERM-Q01");

    SuperconductingQPU* qpuAlpha = new SuperconductingQPU("QPU-SYCAMORE-A", 5.24, 99.85, 12.50, &mainConsole, 128);
    SuperconductingQPU* qpuBeta = new SuperconductingQPU("QPU-SYCAMORE-B", 5.18, 98.40, 24.80, &mainConsole, 256);

    QuantumNode* cluster[2] = { qpuAlpha, qpuBeta };

    for (int i = 0; i < 2; i++) {
        try {
            cluster[i]->executeQuantumCircuit();
        } catch (const DecoherenceException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    int totalClusterQubits = *qpuAlpha + *qpuBeta;
    cout << "\nCombined Cluster Logical Qubit Capacity: " << totalClusterQubits << " Qubits" << endl;

    cout << "\nActive Quantum Nodes: " << QuantumNode::activeNodes << endl;

    for (int i = 0; i < 2; i++) {
        delete cluster[i];
    }

    cout << "Active Nodes After Shutdown: " << QuantumNode::activeNodes << endl;

    return 0;
}
