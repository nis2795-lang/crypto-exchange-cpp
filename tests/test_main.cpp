#include "exchange/tests/TestRegistry.hpp"

int main(int argc, char** argv) {
    return exchange::tests::TestRegistry::instance().run_all(argc, argv);
}
