#include <iostream>
#include <string>
#include <vector>
#include <sstream>

constexpr const char* VERSION = "1.0.0";
constexpr const char* NAME = "lang-cpp";

std::vector<long long> fib(int n) {
    if (n < 0) n = 0;
    if (n > 50) n = 50;
    std::vector<long long> out;
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        out.push_back(a);
        long long next = a + b;
        a = b;
        b = next;
    }
    return out;
}

std::vector<int> primes(int rawLimit) {
    int limit = rawLimit;
    if (limit < 2) limit = 2;
    if (limit > 200) limit = 200;
    std::vector<bool> sieve(static_cast<size_t>(limit + 1), true);
    sieve[0] = false;
    sieve[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (sieve[p]) {
            for (int m = p * p; m <= limit; m += p) sieve[m] = false;
        }
    }
    std::vector<int> out;
    for (int i = 2; i <= limit; ++i) {
        if (sieve[i]) out.push_back(i);
    }
    return out;
}

int parseIntOr(const std::string& value, int fallback) {
    std::istringstream iss(value);
    int parsed = 0;
    if (!(iss >> parsed)) return fallback;
    return parsed;
}

template <typename T>
void printValues(const std::vector<T>& values) {
    for (size_t i = 0; i < values.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << values[i];
    }
    std::cout << '\n';
}

void usage() {
    std::cout
        << "Sunset Polyglot - C++ CLI v" << VERSION << "\n"
        << "Usage: sunset <command> [arg]\n"
        << "Commands:\n"
        << "  hello [name]    Greet someone\n"
        << "  fib [n]         First n Fibonacci numbers (default 10)\n"
        << "  primes [limit]  Primes up to limit (default 30)\n"
        << "  version         Show CLI version\n";
}

int main(int argc, char** argv) {
    std::string cmd = argc > 1 ? argv[1] : "help";
    std::string arg = argc > 2 ? argv[2] : "";

    if (cmd == "hello") {
        std::cout << "Hello, " << (arg.empty() ? "world" : arg)
                  << "! Welcome to C++ x Sunset Polyglot.\n";
    } else if (cmd == "fib") {
        printValues(fib(parseIntOr(arg, 10)));
    } else if (cmd == "primes") {
        printValues(primes(parseIntOr(arg, 30)));
    } else if (cmd == "version") {
        std::cout << NAME << " v" << VERSION << " - sunsetcomp\n";
    } else {
        usage();
    }
    return 0;
}
