#pragma once
#include <string>
#include <functional>
#include <vector>
#include <iostream>
#include <chrono>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <type_traits>
#include "exchange/util/Logger.hpp"

namespace exchange::tests {

using TestFunction = std::function<void()>;

struct TestCase {
    std::string suite_name;
    std::string test_name;
    TestFunction fn;
};

class TestFailure : public std::runtime_error {
public:
    TestFailure(const std::string& msg, const char* file, int line) 
        : std::runtime_error(msg), file_(file), line_(line) {}
    
    const char* file() const { return file_; }
    int line() const { return line_; }
private:
    const char* file_;
    int line_;
};

namespace detail {
    template <typename T, typename = void>
    struct has_ostream_operator : std::false_type {};

    template <typename T>
    struct has_ostream_operator<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<T>())>> : std::true_type {};

    template <typename T>
    void print_val(std::ostream& os, const T& val) {
        if constexpr (has_ostream_operator<T>::value) {
            os << val;
        } else if constexpr (std::is_enum_v<T>) {
            os << static_cast<std::underlying_type_t<T>>(val);
        } else {
            os << "[unprintable value]";
        }
    }
}

template<typename T1, typename T2>
void expect_eq_impl(const T1& val1, const T2& val2, const char* expr1, const char* expr2, const char* file, int line) {
    if (!(val1 == val2)) {
        std::ostringstream oss;
        oss << "\nExpression:\n    " << expr1 << " == " << expr2 << "\n\n"
            << "Expected:\n    ";
        detail::print_val(oss, val2);
        oss << "\n\nActual:\n    ";
        detail::print_val(oss, val1);
        throw TestFailure(oss.str(), file, line);
    }
}

inline void expect_true_impl(bool cond, const char* expr, const char* file, int line) {
    if (!cond) {
        std::ostringstream oss;
        oss << "\nExpression:\n    " << expr << "\n\n"
            << "Expected:\n    true\n\n"
            << "Actual:\n    false";
        throw TestFailure(oss.str(), file, line);
    }
}

class TestRegistry {
private:
    std::vector<TestCase> tests;
    TestRegistry() = default;

public:
    static TestRegistry& instance() {
        static TestRegistry reg;
        return reg;
    }

    void add(const std::string& suite, const std::string& name, TestFunction fn) {
        tests.push_back({suite, name, std::move(fn)});
    }

    int run_all(int argc = 0, char** argv = nullptr) {
        bool run_benchmark = false;
        std::string filter = "";

        if (argc > 1) {
            for (int i = 1; i < argc; ++i) {
                std::string arg = argv[i];
                if (arg == "--benchmark") {
                    run_benchmark = true;
                } else if (arg.rfind("--", 0) == 0) {
                    filter = arg.substr(2); // e.g. --matching -> matching
                    std::transform(filter.begin(), filter.end(), filter.begin(), ::tolower);
                }
            }
        }

        std::vector<TestCase> tests_to_run;
        for (const auto& test : tests) {
            std::string suite_lower = test.suite_name;
            std::transform(suite_lower.begin(), suite_lower.end(), suite_lower.begin(), ::tolower);
            std::string test_lower = test.test_name;
            std::transform(test_lower.begin(), test_lower.end(), test_lower.begin(), ::tolower);

            if (filter.empty() || 
                suite_lower.find(filter) != std::string::npos || 
                test_lower.find(filter) != std::string::npos) {
                tests_to_run.push_back(test);
            }
        }

        std::cout << "[==========] Running " << tests_to_run.size() << " tests.\n";
        if (!filter.empty()) {
            std::cout << "[  FILTER  ] Active filter: " << filter << "\n";
        }
        std::cout << "[----------] Global test environment set-up.\n";
        
        int passed = 0;
        int failed = 0;
        
        auto global_start = std::chrono::high_resolution_clock::now();
        
        for (const auto& test : tests_to_run) {
            std::cout << "[ RUN      ] " << test.suite_name << "." << test.test_name << "\n";
            auto start = std::chrono::high_resolution_clock::now();
            
            try {
                if (run_benchmark) {
                    util::NullLogger null_logger;
                    util::GlobalLogger::set(&null_logger);
                    
                    constexpr int iterations = 1000;
                    std::vector<long long> times(iterations);
                    
                    for (int i = 0; i < iterations; ++i) {
                        auto b_start = std::chrono::high_resolution_clock::now();
                        test.fn();
                        auto b_end = std::chrono::high_resolution_clock::now();
                        times[i] = std::chrono::duration_cast<std::chrono::microseconds>(b_end - b_start).count();
                    }
                    
                    util::GlobalLogger::set(nullptr);
                    
                    std::sort(times.begin(), times.end());
                    long long sum = 0;
                    for (auto t : times) sum += t;
                    long long avg = sum / iterations;
                    
                    std::cout << "\033[32m[       OK ]\033[0m " << test.suite_name << "." << test.test_name << "\n";
                    std::cout << "             Iterations : " << iterations << "\n";
                    std::cout << "             Average : " << avg << " us\n";
                    std::cout << "             Min : " << times.front() << " us\n";
                    std::cout << "             Max : " << times.back() << " us\n";
                    std::cout << "             Median : " << times[iterations / 2] << " us\n";
                    std::cout << "             P95 : " << times[iterations * 95 / 100] << " us\n";
                    std::cout << "             P99 : " << times[iterations * 99 / 100] << " us\n";
                    
                    passed++;
                } else {
                    test.fn();
                    auto end = std::chrono::high_resolution_clock::now();
                    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
                    std::cout << "\033[32m[       OK ]\033[0m " << test.suite_name << "." << test.test_name 
                              << " (" << duration << " ms)\n";
                    passed++;
                }
            } catch(const TestFailure& e) {
                std::cout << "\033[31m[  FAILED  ]\033[0m " << test.suite_name << "." << test.test_name << "\n\n"
                          << "  " << e.file() << ":" << e.line() << "\n\n"
                          << "  Failure in " << test.suite_name << "." << test.test_name << "\n"
                          << e.what() << "\n\n";
                failed++;
            } catch(const std::exception& e) {
                std::cout << "\033[31m[  FAILED  ]\033[0m " << test.suite_name << "." << test.test_name 
                          << " - " << e.what() << "\n";
                failed++;
            } catch(...) {
                std::cout << "\033[31m[  FAILED  ]\033[0m " << test.suite_name << "." << test.test_name 
                          << " - Unknown exception\n";
                failed++;
            }
        }
        
        auto global_end = std::chrono::high_resolution_clock::now();
        auto global_duration = std::chrono::duration_cast<std::chrono::milliseconds>(global_end - global_start).count();
        
        std::cout << "[----------] Global test environment tear-down\n";
        std::cout << "[==========] " << tests_to_run.size() << " test cases ran. (" << global_duration << " ms total)\n\n";
        
        std::cout << "========================================\n\n";
        std::cout << "Tests Run : " << tests_to_run.size() << "\n";
        std::cout << "Passed    : " << passed << "\n";
        std::cout << "Failed    : " << failed << "\n\n";
        std::cout << "========================================\n";
        
        if (failed > 0) {
            return 1;
        }
        
        return 0;
    }
};

class TestRegistrar {
public:
    TestRegistrar(const std::string& suite, const std::string& name, TestFunction fn) {
        TestRegistry::instance().add(suite, name, std::move(fn));
    }
};

} // namespace exchange::tests

#define TEST(TestSuiteName, TestName) \
    void TestSuiteName##_##TestName(); \
    static ::exchange::tests::TestRegistrar registrar_##TestSuiteName##_##TestName(#TestSuiteName, #TestName, &TestSuiteName##_##TestName); \
    void TestSuiteName##_##TestName()

#define EXPECT_EQ(val1, val2) \
    ::exchange::tests::expect_eq_impl((val1), (val2), #val1, #val2, __FILE__, __LINE__)

#define EXPECT_TRUE(cond) \
    ::exchange::tests::expect_true_impl((cond), #cond, __FILE__, __LINE__)

#define ASSERT_EQ(val1, val2) EXPECT_EQ(val1, val2)
#define ASSERT_TRUE(cond) EXPECT_TRUE(cond)
