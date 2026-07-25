sed -i 's/oss << "EXPECT_EQ failed: " << expr1 << " == " << expr2 << "\\n"/oss << "\\nExpression:\\n  " << expr1 << " == " << expr2 << "\\n"/g' include/exchange/tests/TestRegistry.hpp
sed -i 's/<< "      Expected: ";/<< "Expected:\\n  ";/g' include/exchange/tests/TestRegistry.hpp
sed -i 's/detail::print_val(oss, val1);/detail::print_val(oss, val2);/g' include/exchange/tests/TestRegistry.hpp
sed -i 's/oss << "\\n      Actual:   ";/oss << "\\nActual:\\n  ";/g' include/exchange/tests/TestRegistry.hpp
sed -i 's/detail::print_val(oss, val2);/detail::print_val(oss, val1);/g' include/exchange/tests/TestRegistry.hpp
