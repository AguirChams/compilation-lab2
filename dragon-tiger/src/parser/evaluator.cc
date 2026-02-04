#include "evaluator.hh"

namespace ast {

using namespace ast::types;

static inline bool is_true(int v) { return v != 0; }

int Evaluator::visit(const IntegerLiteral& n) {
  return n.value; // selon ton nodes.hh : parfois c'est n.value_, n.value etc.
}

int Evaluator::visit(const Sequence& n) {
  // Dans le sujet : séquence vide => erreur fatale
  if (n.exprs.empty()) { // adapte le champ si différent : n.expressions, n.seq, etc.
    utils::error(n.loc, "evaluation error: empty sequence () is not allowed");
    return 0;
  }

  int last = 0;
  for (const Expr* e : n.exprs) {
    last = eval(e);
  }
  return last;
}

int Evaluator::visit(const IfThenElse& n) {
  const int cond = eval(n.condition); // adapte noms : n.condition_, etc.
  if (is_true(cond)) {
    return eval(n.then_part);
  } else {
    return eval(n.else_part);
  }
}

int Evaluator::visit(const BinaryOperator& n) {
  const int lhs = eval(n.left);   // adapte : n.left_, n.lhs, etc.
  const int rhs = eval(n.right);  // adapte : n.right_, n.rhs, etc.

  switch (n.op) { // adapte : n.op_, n.oper, etc. (enum d'opérateurs)
    case o_plus:   return lhs + rhs;
    case o_minus:  return lhs - rhs;
    case o_times:  return lhs * rhs;

    case o_divide:
      if (rhs == 0) {
        utils::error(n.loc, "evaluation error: division by zero");
        return 0;
      }
      return lhs / rhs;

    // Comparaisons -> 1/0
    case o_eq:   return (lhs == rhs) ? 1 : 0;
    case o_neq:  return (lhs != rhs) ? 1 : 0;
    case o_lt:   return (lhs <  rhs) ? 1 : 0;
    case o_le:   return (lhs <= rhs) ? 1 : 0;
    case o_gt:   return (lhs >  rhs) ? 1 : 0;
    case o_ge:   return (lhs >= rhs) ? 1 : 0;

    // Si jamais ton AST a des opérateurs booléens (souvent AND/OR sont désucrés en IfThenElse)
    case o_and:  return (is_true(lhs) && is_true(rhs)) ? 1 : 0;
    case o_or:   return (is_true(lhs) || is_true(rhs)) ? 1 : 0;

    default:
      utils::error(n.loc, "evaluation error: unsupported binary operator");
      return 0;
  }
}

} // namespace ast
