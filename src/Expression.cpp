#include "Expression.hpp"

#include "VarState.hpp"
#include "utils/Error.hpp"

ConstExpression::ConstExpression(int value) : value_(value) {}

int ConstExpression::evaluate(const VarState& state) const { return value_; }

VariableExpression::VariableExpression(std::string name) : name_(std::move(name)) {}

int VariableExpression::evaluate(const VarState& state) const {
  return state.getValue(name_);
}

CompoundExpression::CompoundExpression(std::unique_ptr<Expression> left, char op, std::unique_ptr<Expression> right)
    : left_(std::move(left)), op_(op), right_(std::move(right)) {}

int CompoundExpression::evaluate(const VarState& state) const {
  int leftVal = left_->evaluate(state);
  int rightVal = right_->evaluate(state);
  if (op_ == '+') return leftVal + rightVal;
  if (op_ == '-') return leftVal - rightVal;
  if (op_ == '*') return leftVal * rightVal;
  if (op_ == '/') {
    if (rightVal == 0) throw BasicError("DIVIDE BY ZERO");
    return leftVal / rightVal;
  }
  throw BasicError("SYNTAX ERROR");
}