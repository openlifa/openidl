// A second unit of a test program that makes an object of an interface the program
// makes as well: what `make' instantiates has to link from both (MinGW with GCC
// 16.2 and `import std' defines a function-local tag of `make_shared' in each).
export module generated_tests;

import std;
import openidl;
import kinds;

export std::shared_ptr<kinds::Probe> made_in_another_unit(openidl::Side& host) { return host.make<kinds::Probe>(); }
