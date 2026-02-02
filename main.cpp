//==================================================================================================
//  Example:  Generating Closely‑Related Classes with the Pre‑Processor and
//  NTTPs                  //
//==================================================================================================

//---------------------------------------------
//  1.  Required headers
//---------------------------------------------
#include <iostream>

//---------------------------------------------
//  2.  Pre‑processor utilities
//---------------------------------------------
//
//  CONCAT() concatenates two tokens **at compile time**.
//  `A ## B` literally glues A and B together before the compiler ever sees
//  them. There is *no* runtime cost.
//
#define CONCAT(A, B) A##B

//---------------------------------------------
//  3.  Library code we cannot change
//---------------------------------------------
//
//  Imagine these free functions live inside a vendor library.
//  Their names follow the pattern  <Category>FunctionOne().
//
int FooFunctionOneTest() {
	return 1;
}

int BarFunctionOneTest() {
	return -1;
}

//---------------------------------------------
//  4.  Generic wrapper driven by an NTTP
//---------------------------------------------
//
//  ‑ `Func` is a **non‑type template parameter** holding a *function pointer*.
//  ‑ At instantiation the compiler substitutes the pointer’s *value*, so calls
//  are
//    resolved at compile time and inlined in practice.
//
template <int (*Func)()>
class UsesTemplates {
public:
	int CallFunction() {
		return Func();	// always use braces
	}
};

//---------------------------------------------
//  5.  Convenience macro for class instantiation
//---------------------------------------------
//
//  ‑ The caller supplies a *category prefix* (Foo / Bar / …).
//  ‑ CONCAT builds the required symbol name <Prefix>FunctionOne.
//  ‑ The resulting token is fed to the template as a pointer.
//
//  Example:  TEMPLATE_CLASS(Foo) -> UsesTemplates<&FooFunctionOne>
//
#define TEMPLATE_CLASS(PREFIX) UsesTemplates<&CONCAT(PREFIX, FunctionOneTest)>

//---------------------------------------------
//  6.  Demonstration
//---------------------------------------------
int main() {
	TEMPLATE_CLASS(Foo) fooClass;  // Expands to UsesTemplates<&FooFunctionOne>
	TEMPLATE_CLASS(Bar) barClass;  // Expands to UsesTemplates<&BarFunctionOne>

	const auto fooValue{fooClass.CallFunction()};
	const auto barValue{barClass.CallFunction()};

	std::cout << "Foo = " << fooValue << '\n';
	std::cout << "Bar = " << barValue << '\n';
	return 0;
}
