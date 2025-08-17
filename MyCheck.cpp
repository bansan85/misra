#include <clang-tidy/ClangTidy.h>
#include <clang-tidy/ClangTidyCheck.h>
#include <clang-tidy/ClangTidyModule.h>
#include <clang-tidy/ClangTidyModuleRegistry.h>
#include <clang/ASTMatchers/ASTMatchFinder.h>

using namespace clang::ast_matchers;

namespace clang {
namespace tidy {
namespace misra {

class MyCheck : public ClangTidyCheck {
public:
  MyCheck(StringRef Name, ClangTidyContext *Context)
      : ClangTidyCheck(Name, Context) {}

  void registerMatchers(MatchFinder *Finder) override {
    Finder->addMatcher(functionDecl(isMain()).bind("main"), this);
  }

  void check(const MatchFinder::MatchResult &Result) override {
    if (const auto *F = Result.Nodes.getNodeAs<FunctionDecl>("main"))
      diag(F->getLocation(), "found main function");
  }
};

} // namespace misra
} // namespace tidy
} // namespace clang

extern "C" clang::tidy::ClangTidyModule *clangTidyModuleFactory() {
  using namespace clang::tidy;
  class MyModule : public ClangTidyModule {
  public:
    void addCheckFactories(ClangTidyCheckFactories &Factories) override {
      Factories.registerCheck<clang::tidy::misra::MyCheck>("misra-01");
    }
  };
  return new MyModule();
}