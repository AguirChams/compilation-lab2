#include "../ast/nodes.hh"  
#include "../utils/errors.hh"

namespace ast {

class Evaluator final : public ast::ConstASTIntVisitor {
public:
  // Point d’entrée pratique
  int eval(const ast::types::Expr* e) {
    if (!e) {
      utils::error(utils::nl, "evaluation error: null expression");
      return 0;
    }
    return e->accept(*this);
  }

  // --- Nœuds supportés ---
  int visit(const ast::types::IntegerLiteral& n) override;
  int visit(const ast::types::BinaryOperator& n) override;
  int visit(const ast::types::Sequence& n) override;
  int visit(const ast::types::IfThenElse& n) override;

  // --- Tous les autres nœuds doivent lever une erreur fatale ---
  // Si ton ConstASTIntVisitor fournit déjà des implémentations par défaut,
  // tu peux ne rien faire ici. Sinon, on peut ajouter un helper :
  template <class NodeT>
  int unsupported(const NodeT& n, const char* name) {
    utils::error(n.loc, std::string("evaluation error: unsupported node: ") + name);
    return 0;
  }
};

} // namespace ast
