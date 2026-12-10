#include <cassert>
#include <cstdlib>
#include <fstream>
#include <string>

int main() {
    // Smoke-test the interactive application using scripted input.
    {
        std::ofstream input("main_test_input.txt");
        assert(input.good());
        input << "q\nN\n";
    }
    int result = std::system("./game < main_test_input.txt > main_test_output.txt");
    assert(result == 0);

    std::ifstream output("main_test_output.txt");
    assert(output.good());
    std::string contents((std::istreambuf_iterator<char>(output)),
                         std::istreambuf_iterator<char>());
    assert(contents.find("Thanks for playing") != std::string::npos);
    return 0;
}
