#include <iostream>
#include <vector>
#include <print>

// define available operations
enum class Op
{
  PUSH,
  PRINT,
  ADD,
  SUB,
  HALT,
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
    }
    return "(?)";
}

// avoid guards for each Operation: ask the instruction how many values it needs
std::size_t needs(Op op) {
    switch(op) {
        case Op::ADD: { return 2; }
        case Op::SUB: { return 2; }
        case Op::PRINT: { return 1; }
        case Op::HALT: { return 0; }
        case Op::PUSH: { return 0; }
    }
}

struct VM
{
private:
    int pc {};
public:
    bool running = true;
    std::vector<int> stack{};
    std::vector<Instr> code{};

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

        // bounds check to protect our read
        if (!running || pc >= static_cast<int>(code.size()))
        {
            running = false;
            return;
        }

        const Instr& instr = code[pc];

        if (stack.size() < needs(instr.op))
        {
            std::cout << "fail at pc=" << pc << " instr " << OpName(instr.op) << " requires " << needs(instr.op) << " values, stack has " << stack.size() << '\n';
            running = false;
            return;
        }

        switch(instr.op)
        {
            case Op::PUSH:
        {
            stack.push_back(instr.Operand);
            break;
        }
            case Op::ADD:
        {
            int b = stack.back();
            stack.pop_back();
            int a = stack.back();
            stack.pop_back();
            stack.push_back(b + a);
            break;
        }
            case Op::SUB:
        {
            int b = stack.back();
            stack.pop_back();
            int a = stack.back();
            stack. pop_back();
            stack.push_back(a - b);
            break;
        }
            case Op::PRINT:
        {
            int x = stack.back();
            stack.pop_back();
            std::cout << x << '\n';
            break;
        }
            case Op::HALT:
        {
            running = false;
            break;
        }
        }
        ++pc;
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
    VM vm;
    vm.code = { {Op::PUSH, 8}, {Op::PUSH, -7}, {Op::SUB, 0}, {Op::PUSH, 89}, {Op::PUSH, 123}, {Op::ADD, 0}, {Op::PRINT, 0} };
    while (vm.running) {
        vm.dump();
        std::cin.get();
        vm.step();
    }
    return 0;
}
