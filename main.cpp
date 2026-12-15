#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
#include <queue>

class Gate {
    public:
        virtual bool evaluate(const std::vector<bool>& inputs) = 0;
        virtual ~Gate() = default; 
};

class AndGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            for(bool input : inputs) 
            {
                if(input == false) 
                {
                    return false;
                }
            }
            return true;
        }
        ~AndGate() override = default;
};

class OrGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            for(bool input : inputs)
            {
                if(input == true)
                {
                    return true;
                }
            }
            return false;
        }
        ~OrGate() override = default;
};

class NotGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            if(inputs.size() != 1)
            {
                throw std::invalid_argument("Exact 1 input needed for Not Gate");
            }
            return !inputs[0];
        }
        ~NotGate() override = default;
};

class NandGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            for(bool input : inputs)
            {
                if(input == false)
                {
                    return true;
                }
            }
            return false;
        }
        ~NandGate() override = default;
};

class NorGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            for(bool input : inputs)
            {
                if(input == true)
                {
                    return false;
                }
            }
            return true;
        }
        ~NorGate() override = default;
};

class XorGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            int count = 0;
            for(bool input : inputs)
            {
                if(input == true)
                {
                    count++;
                }
            }
            return count % 2 == 1;
        }
        ~XorGate() override = default;
};

class XnorGate : public Gate {
    public:
        bool evaluate(const std::vector<bool> &inputs) override {
            int count = 0;
            for(bool input : inputs)
            {
                if(input == true)
                {
                    count++;
                }
            }
            return !(count % 2 == 1);
        }
        ~XnorGate() override = default;
};

struct Connection {
    int SourceGate;
    int DestinationGate;
};

class Circuit {
    private:
        std::vector<std::unique_ptr<Gate>> gates;
        std::vector<std::vector<Connection>> gateIO;
        std::vector<std::vector<int>> dependents;
    public:
        int getIncomingCount(int gateIdx) const {
            return static_cast<int>(gateIO[gateIdx].size());
        }

        bool hasIncomingConnection(int gateIdx) const {
            return !gateIO[gateIdx].empty();
        }

        void addGate(std::unique_ptr<Gate> gate) {
            gates.push_back(std::move(gate));
            gateIO.emplace_back();
            dependents.emplace_back();
        }

        void addConnection(int source, int destination) {
            if(source < 0 || source >= gates.size() || destination < 0 || destination >= gates.size())
            {
                throw std::out_of_range("Invalid gate index");
            }
            gateIO[destination].push_back({source, destination});
            dependents[source].push_back(destination);
        }

        std::vector<int> TopoSort() {
            std::vector<int> indegree(gates.size(), 0);
            std::vector<int> Topo;
            std::queue<int> Queue;
            for(int idx = 0; idx < gates.size(); idx++)
            {
                indegree[idx] = gateIO[idx].size();
            }
            for(int idx = 0; idx < gates.size(); idx++)
            {
                if(indegree[idx] == 0) Queue.push(idx);
            }
            while(!Queue.empty())
            {
                int top = Queue.front();
                Topo.push_back(top);
                Queue.pop();
                for(int val : dependents[top])
                {
                    indegree[val]--;
                    if(indegree[val] == 0) Queue.push(val);
                }
            }
            if(Topo.size() != gates.size())
            {
                throw std::runtime_error("Cycle detected in Circuit");
            }
            return Topo;
        }

        std::vector<bool> evaluateCircuit(const std::vector<std::vector<bool>>& inputs) {
            if(inputs.size() != gates.size())
            {
                throw std::invalid_argument("Input size must match number of gates");
            }
            std::vector<int> TopoOrder = TopoSort();
            std::vector<bool> results(gates.size());
            for(int gateIdx : TopoOrder)
            {
                std::vector<bool> currentInputs;
                if(gateIO[gateIdx].empty())
                {
                    currentInputs = inputs[gateIdx];
                }
                else
                { 
                    for(const Connection &connect : gateIO[gateIdx])
                    {
                        currentInputs.push_back(results[connect.SourceGate]);
                    }
                }
                results[gateIdx] = gates[gateIdx]->evaluate(currentInputs);
            } 
            return results;   
    }
};


int main() {
    Circuit circuit;
    std::vector<std::vector<bool>> inputs;
    std::vector<int> inputCounts;
    int NoGates;
    std::cout << "Enter the number of gates: ";
    std::cin >> NoGates;
    for(int idx = 0; idx < NoGates; idx++)
    {
        int GateNumber;
        int numInputs;
        std::cout << "Enter gate type for gate(1 : AND, 2 : OR, 3 : NOT, 4 : NAND, 5 : NOR, 6 : XOR, 7 : XNOR) " << idx << ": ";
        std::cin >> GateNumber;
        std::cout << "Enter number of inputs: ";
        std::cin >> numInputs;
        if(GateNumber == 3 && numInputs != 1) 
        {
            std::cerr << "NOT gate requires exactly 1 input\n";
            return 1;
        }
        if(GateNumber != 3 && numInputs < 2) 
        {
            std::cerr << "This gate requires at least 2 inputs\n";
            return 1;
        }
        inputCounts.push_back(numInputs);
        switch(GateNumber)
        {
            case 1:
                circuit.addGate(std::make_unique<AndGate>()); 
                break;
            case 2: 
                circuit.addGate(std::make_unique<OrGate>()); 
                break;
            case 3: 
                circuit.addGate(std::make_unique<NotGate>()); 
                break;
            case 4:
                circuit.addGate(std::make_unique<NandGate>());
                break;
            case 5: 
                circuit.addGate(std::make_unique<NorGate>());
                break;
            case 6: 
                circuit.addGate(std::make_unique<XorGate>()); 
                break;
            case 7: 
                circuit.addGate(std::make_unique<XnorGate>());
                break;
            default:
                std::cerr << "Invalid gate type\n";
                return 1;
        }
    }
    int NoConnections;
    std::cout << "Enter number of connections: ";
    std::cin >> NoConnections;
    for(int idx = 0; idx < NoConnections; idx++)
    {
        int source, destination;
        std::cout << "Enter source and destination gate: ";
        std::cin >> source >> destination;
        circuit.addConnection(source, destination);
    }
    for(int idx = 0; idx < NoGates; idx++)
    {
        if(circuit.hasIncomingConnection(idx) && circuit.getIncomingCount(idx) != inputCounts[idx]) 
        {
            std::cerr << "Incorrect number of connections for gate " << idx << '\n';
            return 1;
        }
    }
    for(int idx = 0; idx < NoGates; idx++)
    {
        std::vector<bool> terms;
        if(!circuit.hasIncomingConnection(idx))
        {
            for(int it = 0; it < inputCounts[idx]; it++)
            {
                bool inVal;
                std::cout << "Enter input " << it << " for gate " << idx << ": ";
                std::cin >> inVal;
                terms.push_back(inVal);
            }
        }
        inputs.push_back(terms);
    }

    try
    {
        auto results = circuit.evaluateCircuit(inputs);
        for(int idx = 0; idx < results.size(); idx++)
        {
            std::cout << "Gate " << idx << ": " << std::boolalpha << results[idx] << "  ";
        }
        std::cout << '\n';
    }

    catch(const std::exception& exc)
    {
        std::cerr << exc.what() << '\n';
    }
    return 0;
}
