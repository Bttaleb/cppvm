#include <iostream>
#include <vector>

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

// running code
std::vector<Instr> code{ {Op::PUSH, 7}, {Op::PRINT, 0} };

// or can return a string_view: read only window onto existing text (same cost as pointer)
// cout << const char* reads chars until '\0' (dereferences the pointer)
// so this must never return nullptr. Unknown ops get (?) instead
const char* OpName(Op op) {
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

int main() {

  std::vector<int> stack;
  int pc = 0;
  bool running = true;

  while (pc < static_cast<int>(code.size()) && running)
  {

    Instr instr = code[pc];

    if (stack.size() < needs(instr.op)) {
        std::cout << "fail at pc=" << pc << " instr " << OpName(instr.op) << " requires " << needs(instr.op) << " values, stack has " << stack.size() << '\n';
        break;
    }

    switch (instr.op)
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
          stack.pop_back();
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
        running = false;
        break;
    }
    ++pc;
  }
}
