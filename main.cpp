#include <climits>
#include <iostream>
#include <vector>

#define SLOT_INDEX 16

// define available operations
enum class Op
{
  PUSH,
  PRINT,
  ADD,
  SUB,
  HALT,
  MULT,
  DIV,
  MOD,
  STORE,
  LOAD,
  JMP,
  JZ
};

// a single instruction: Operation and value to operate on
struct Instr
{
  Op op{};
  int Operand{};
};

// cout << const char* reads chars until '\0' (dereferences the pointer)
// so this must never return nullptr. Unknown ops get (?) instead
const char* OpName(Op op) {
// or can return a string_view: read only window onto existing text (same cost as pointer)
    switch (op) {
        case Op::ADD: { return "(ADD)"; }
        case Op::SUB: { return "(SUB)"; }
        case Op::PRINT: { return "(PRINT)"; }
        case Op::HALT: { return "(HALT)"; }
        case Op::PUSH: { return "(PUSH)"; }
        case Op::MULT: { return "(MULT)"; }
        case Op::DIV: { return "(DIV)"; }
        case Op::MOD: { return "(MOD)"; }
        case Op::STORE: { return "(STORE)"; }
        case Op::LOAD: { return "(LOAD)"; }
        case Op::JMP: { return "(JMP)"; }
        case Op::JZ: { return "(JZ)"; }
    }
    return "(?)";
}

// avoid guards for each Operation: ask the instruction how many values it needs
std::size_t needs(Op op) {
    switch(op) {
        case Op::ADD: { return 2; }
        case Op::SUB: { return 2; }
        case Op::MULT: { return 2;}
        case Op::DIV: { return 2;}
        case Op::MOD: { return 2;}
        case Op::PRINT: { return 1; }
        case Op::HALT: { return 0; }
        case Op::PUSH: { return 0; }
        case Op::STORE: { return 1; }
        case Op::LOAD: { return 0; }
        case Op::JMP: { return 0; }
        case Op::JZ: { return 1; }
    }
    return 0;
}


struct VM
{
private:
    int pc {};
    int pop()
    {
        int value = stack.back();
        stack.pop_back();
        return value;
    }
public:
    bool running = true;
    std::vector<int> stack{};
    std::vector<Instr> code{};
    std::vector<int> slot = std::vector<int>(SLOT_INDEX);

    // A VM must be created with its program, so it's never half ready
    // (running with empty code)
    explicit VM(const std::vector<Instr>& program)
        : code{program}
    {}

    // const makes our compiler enforce "read dont modify" on our pc
    int getPc() const { return this->pc; }
    void dump() const
    {
        std::cout << "pc=" << pc << " ";
        if (pc < static_cast<int>(code.size())) {
            const Instr& instr = code[pc];
            std::cout << OpName(instr.op) << " ";
        }
        std::cout << "stack=[";
        for (int x : stack)
        {
            std::cout << x << " ";
        }
        std::cout << "]" << '\n';
    }
    // a step: 1. a program is not running; 2. a program executes it's next instruction; 3. a program stops
    void step()
    {

        // bounds check to protect code[pc] read
        if (!running || pc >= static_cast<int>(code.size()))
        {
            running = false;
            return;
        }

        // read the first instruction (pc=0), then increment pc for the next step()
        const Instr& instr = code[pc];

        // underflow check to protect our peek
        if (stack.size() < needs(instr.op))
        {
            std::cout << "fail at pc=" << pc << " instr " << OpName(instr.op) << " requires " << needs(instr.op) << " values, stack has " << stack.size() << '\n';
            running = false;
            return;
        }

        // division check to protect from undef behavior
        auto canDivMod = [](int a, int b) { return (b != 0) && !(a == INT_MIN && b == -1); };
        if (instr.op == Op::MOD || instr.op == Op::DIV)
        {
            int b = stack.back();
            int a = stack[stack.size() - 2];
            if (!canDivMod(a, b))
            {
                std::cout << "undef at pc=" << pc << " cannot perform " << a << " " << OpName(instr.op) << " " << b << '\n';
                running = false;
                return;
            }
        }

        // store/load check to guard slot bounds
        auto inBounds = [](int n, int size) { return (n >= 0) && (n < size); };
        if (instr.op == Op::STORE || instr.op == Op::LOAD)
        {
            if (!inBounds(instr.Operand, slot.size()))
            {
                std::cout << "undef at pc=" << pc << " cannot perform " << OpName(instr.op) << " on slot index n=" << instr.Operand << '\n';
                running = false;
                return;
            }
        }
        
        // guard against invalid JMP/JZ targets
        if (instr.op == Op::JMP || instr.op == Op::JZ)
        {
            if (!inBounds(instr.Operand, code.size()))
            {
                std::cout << "undef at pc=" << pc << " cannot perform " << OpName(instr.op) << " to line n=" << instr.Operand << '\n';
                running = false;
                return;
            }
        }

        ++pc;

        // all operations should be safe by this point, safety checks are required above
        switch(instr.op)
        {
            case Op::PUSH:
        {
            stack.push_back(instr.Operand);
            break;
        }
            case Op::ADD:
        {
            int b = pop();
            int a = pop();
            stack.push_back(b + a);
            break;
        }
            case Op::SUB:
        {
            int b = pop();
            int a = pop();
            stack.push_back(a - b);
            break;
        }
            case Op::MULT:
        {
            int b = pop();
            int a = pop();
            stack.push_back(a * b);
            break;
        }
            case Op::DIV:
        {
            int b = pop();
            int a = pop();
            stack.push_back(a / b);
            break;
        }
            case Op::MOD:
        {
            int b = pop();
            int a = pop();
            stack.push_back(a % b);
            break;
        }
            case Op::STORE:
        {
            slot[instr.Operand] = pop();
            break;
        }
            case Op::LOAD:
        {
            stack.push_back(slot[instr.Operand]);
            break;
        }
            case Op::PRINT:
        {
            int x = stack.back();
            stack.pop_back();
            std::cout << "PRINTED: " << x << '\n';
            break;
        }
            case Op::HALT:
        {
            running = false;
            break;
        }
            case Op::JMP:
        {
            pc = instr.Operand;
            break;
        }
            case Op::JZ:
            int x = pop();
            if (x == 0) { pc = instr.Operand; }
            break;
        }
    }
    // running a program is a full series of steps
    void run()
    {
        while (running)
        {
            step();
        }
    }
};

int main() {
    std::vector<Instr> program{ {Op::PUSH, 1}, {Op::PRINT, 0}, {Op::JMP, 9} };
    VM vm{program};
    while (vm.running) {
        vm.dump();
        std::cin.get();
        vm.step();
    }
    return 0;
}
